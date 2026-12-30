// tetrivw.cpp : implementation of the CTetrisView class
//

#include "stdafx.h"
#include "tetris.h"

#include "tetridoc.h"
#include "tetrivw.h"
#include "splash.h"
#include "options.h"
#include "namedlg.h"
#include "hiscore.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// The colour of each piece, 1 to 7. Which piece is where is the
// document's business; how it looks is the view's.

static COLORREF argbPiece[CTetrisDoc::NUM_PIECES] =
{
    RGB(192, 192, 192),     // 1: O, light grey
    RGB(  0, 128, 128),     // 2: S, cyan
    RGB(  0,   0, 128),     // 3: Z, blue
    RGB(128,   0,   0),     // 4: I, red
    RGB(128, 128, 128),     // 5: T, dark grey
    RGB(  0, 255,   0),     // 6: L, light green
    RGB(  0, 128,   0)      // 7: J, green
};

/////////////////////////////////////////////////////////////////////////////
// CTetrisView

IMPLEMENT_DYNCREATE(CTetrisView, CView)

BEGIN_MESSAGE_MAP(CTetrisView, CView)
    //{{AFX_MSG_MAP(CTetrisView)
    ON_COMMAND(ID_GAME_GRID, OnGameGrid)
    ON_UPDATE_COMMAND_UI(ID_GAME_GRID, OnUpdateGameGrid)
    ON_WM_KEYDOWN()
    ON_WM_TIMER()
    ON_COMMAND(ID_GAME_PAUSE, OnGamePause)
    ON_UPDATE_COMMAND_UI(ID_GAME_PAUSE, OnUpdateGamePause)
    ON_WM_KILLFOCUS()
    ON_COMMAND(ID_GAME_OPTIONS, OnGameOptions)
    //}}AFX_MSG_MAP
    // The field of the status bar: ClassWizard does not know it
    ON_UPDATE_COMMAND_UI(ID_INDICATOR_PAUSE, OnUpdatePauseField)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTetrisView construction/destruction

CTetrisView::CTetrisView()
{
    // The options from TETRIS.INI, or the defaults at the first start
    CWinApp* pApp = AfxGetApp();
    m_bGrid = pApp->GetProfileInt("Options", "Grid", FALSE);
    m_bAutoPause = pApp->GetProfileInt("Options", "AutoPause", TRUE);
    m_crBoard = atol(pApp->GetProfileString("Options", "BoardColor", "0"));

    m_bPaused = FALSE;
    m_brBoard.CreateSolidBrush(m_crBoard);
    m_nInterval = 0;
    m_rcPiece.SetRectEmpty();

    for (int i = 0; i < CTetrisDoc::NUM_PIECES; i++)
        m_abrPiece[i].CreateSolidBrush(argbPiece[i]);

    m_bmTitle.LoadBitmap(IDB_TITLE);
    m_bmScore.LoadBitmap(IDB_SCORE);
    m_bmGameOver.LoadBitmap(IDB_GAMEOVER);

    m_fontScore.CreateFont(-28, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                           ANSI_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                           PROOF_QUALITY, VARIABLE_PITCH | FF_SWISS, "Arial");
}

CTetrisView::~CTetrisView()
{
}

BOOL CTetrisView::PreCreateWindow(CREATESTRUCT& cs)
{
    // No border, so that the client area is exactly CLIENT_CX by CLIENT_CY,
    // and a window class with a black background.
    cs.style &= ~WS_BORDER;
    cs.lpszClass = AfxRegisterWndClass(0,
        AfxGetApp()->LoadStandardCursor(IDC_ARROW),
        (HBRUSH)::GetStockObject(BLACK_BRUSH));

    return CView::PreCreateWindow(cs);
}

// The document has changed. The hint says what: only the falling piece,
// or anything. Invalidate only what has to be drawn again.
void CTetrisView::OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint)
{
    if (lHint == CTetrisDoc::HINT_PIECE)
    {
        InvalidateRect(m_rcPiece, FALSE);   // where the piece was
        m_rcPiece = PieceRect();
        InvalidateRect(m_rcPiece, FALSE);   // where it is now
    }
    else if (lHint == CTetrisDoc::HINT_BOARD)
    {
        // A piece has landed: the board and the score have changed
        InvalidateRect(BoardRect(), FALSE);
        InvalidateRect(BitmapRect(&m_bmScore, SCORE_X, SCORE_Y), FALSE);
        if (GetDocument()->IsGameOver())
            InvalidateRect(BitmapRect(&m_bmGameOver, GAMEOVER_X, GAMEOVER_Y), FALSE);
        m_rcPiece = PieceRect();
    }
    else
    {
        m_rcPiece = PieceRect();
        Invalidate();
    }
}

// A new game: called after OnNewDocument, the first time and after
// every New Game. Start the clock that makes the pieces fall.
void CTetrisView::OnInitialUpdate()
{
    CView::OnInitialUpdate();           // calls OnUpdate with hint 0

    m_bPaused = FALSE;
    m_nInterval = GetDocument()->GetDropInterval();
    if (!SetTimer(ID_TIMER_DROP, m_nInterval, NULL))
        AfxMessageBox("Windows has no timer left for Tetris. "
                      "Close another program, and choose New Game.",
                      MB_OK | MB_ICONSTOP);
}

/////////////////////////////////////////////////////////////////////////////
// Where things are

// The inside of the frame: the cells, the column right of them, and
// the grid. The frame's lines are outside.
CRect CTetrisView::BoardRect()
{
    return CRect(BOARD_X, BOARD_Y,
                 BOARD_X + CTetrisDoc::COLS * CELL + 1,
                 BOARD_Y + CTetrisDoc::ROWS * CELL);
}

CRect CTetrisView::CellRect(int col, int row)
{
    return CRect(BOARD_X + col * CELL, BOARD_Y + row * CELL,
                 BOARD_X + (col + 1) * CELL, BOARD_Y + (row + 1) * CELL);
}

// The smallest rectangle around the four cells of the falling piece.
CRect CTetrisView::PieceRect()
{
    CPoint aCells[4];
    GetDocument()->GetPieceCells(aCells);

    CRect rc;
    rc.SetRectEmpty();
    for (int i = 0; i < 4; i++)
        rc |= CellRect(aCells[i].x, aCells[i].y);
    return rc;
}

CRect CTetrisView::BitmapRect(CBitmap* pBitmap, int x, int y)
{
    BITMAP bm;
    if (!pBitmap->GetObject(sizeof(bm), &bm))
        return CRect(0, 0, 0, 0);
    return CRect(x, y, x + bm.bmWidth, y + bm.bmHeight);
}

/////////////////////////////////////////////////////////////////////////////
// CTetrisView drawing

void CTetrisView::OnDraw(CDC* pDC)
{
    CTetrisDoc* pDoc = GetDocument();

    DrawBitmap(pDC, &m_bmTitle, (CLIENT_CX - 360) / 2, 10);
    DrawBitmap(pDC, &m_bmScore, SCORE_X, SCORE_Y);
    DrawScore(pDC, pDoc->GetLines(), pDoc->GetPoints(), pDoc->GetLevel());
    DrawFrame(pDC);
    DrawBoard(pDC);
    if (pDoc->IsGameOver())
        DrawBitmap(pDC, &m_bmGameOver, GAMEOVER_X, GAMEOVER_Y);
}

// The board: drawn into a bitmap first, and copied to the screen in one
// BitBlt, so that the screen never shows it half drawn.
void CTetrisView::DrawBoard(CDC* pDC)
{
    CRect rcBoard = BoardRect();
    if (!pDC->RectVisible(rcBoard))
        return;

    CTetrisDoc* pDoc = GetDocument();

    // The bitmap must be compatible with the screen, not with the memory
    // DC, which starts with a bitmap of 1 by 1 monochrome pixel. It is
    // created on the first paint and kept for all others.
    CDC dcMem;
    dcMem.CreateCompatibleDC(pDC);
    if (m_bmBoard.m_hObject == NULL)
        m_bmBoard.CreateCompatibleBitmap(pDC, rcBoard.Width(), rcBoard.Height());
    CBitmap* pOldBitmap = dcMem.SelectObject(&m_bmBoard);

    // Move the origin, so that the board's top left corner falls on the
    // bitmap's (0, 0). The helpers then draw at the usual coordinates.
    dcMem.SetViewportOrg(-rcBoard.left, -rcBoard.top);

    dcMem.FillRect(rcBoard, &m_brBoard);
    if (m_bGrid)
        DrawGrid(&dcMem);

    for (int row = 0; row < CTetrisDoc::ROWS; row++)
        for (int col = 0; col < CTetrisDoc::COLS; col++)
        {
            int nPiece = pDoc->GetCell(col, row);
            if (nPiece != 0)
                DrawCell(&dcMem, col, row, nPiece);
        }

    // At the end of the game, the last piece is part of the board, and
    // a new one may not fit: draw no falling piece then.
    if (!pDoc->IsGameOver())
    {
        CPoint aCells[4];
        pDoc->GetPieceCells(aCells);
        for (int i = 0; i < 4; i++)
            DrawCell(&dcMem, aCells[i].x, aCells[i].y, pDoc->GetPiece());
    }

    pDC->BitBlt(rcBoard.left, rcBoard.top, rcBoard.Width(), rcBoard.Height(),
                &dcMem, rcBoard.left, rcBoard.top, SRCCOPY);
    dcMem.SelectObject(pOldBitmap);
}

// One cell: filled with the piece's colour, with a black outline one
// pixel inside.
void CTetrisView::DrawCell(CDC* pDC, int col, int row, int nPiece)
{
    CRect rc = CellRect(col, row);
    pDC->FillRect(rc, &m_abrPiece[nPiece - 1]);

    CPen*   pOldPen   = (CPen*)pDC->SelectStockObject(BLACK_PEN);
    CBrush* pOldBrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);
    rc.InflateRect(-1, -1);
    pDC->Rectangle(rc);
    pDC->SelectObject(pOldBrush);
    pDC->SelectObject(pOldPen);
}

// The double white frame of the original, as one closed line.
void CTetrisView::DrawFrame(CDC* pDC)
{
    int l = BOARD_X;
    int t = BOARD_Y;
    int r = BOARD_X + CTetrisDoc::COLS * CELL;
    int b = BOARD_Y + CTetrisDoc::ROWS * CELL;

    CPen* pOldPen = (CPen*)pDC->SelectStockObject(WHITE_PEN);
    pDC->MoveTo(l - 1, t);
    pDC->LineTo(l - 1, b);
    pDC->LineTo(r + 1, b);
    pDC->LineTo(r + 1, t);
    pDC->LineTo(r + 3, t);
    pDC->LineTo(r + 3, b + 2);
    pDC->LineTo(l - 3, b + 2);
    pDC->LineTo(l - 3, t);
    pDC->LineTo(l - 1, t);
    pDC->SelectObject(pOldPen);
}

// The grid of the original: white lines between the cells. The cells
// are drawn afterwards and cover it, so it shows only where the board
// is empty.
void CTetrisView::DrawGrid(CDC* pDC)
{
    int r = BOARD_X + CTetrisDoc::COLS * CELL;
    int b = BOARD_Y + CTetrisDoc::ROWS * CELL;

    CPen* pOldPen = (CPen*)pDC->SelectStockObject(WHITE_PEN);
    for (int col = 1; col <= CTetrisDoc::COLS; col++)
    {
        int x = BOARD_X - 1 + col * CELL;
        pDC->MoveTo(x, BOARD_Y);
        pDC->LineTo(x, b);
    }
    for (int row = 0; row <= CTetrisDoc::ROWS; row++)
    {
        int y = BOARD_Y + row * CELL;
        pDC->MoveTo(BOARD_X - 1, y);
        pDC->LineTo(r - 1, y);
    }
    pDC->SelectObject(pOldPen);
}

// Copy a bitmap to (x, y) at its own size, unless it is outside the
// area being painted.
void CTetrisView::DrawBitmap(CDC* pDC, CBitmap* pBitmap, int x, int y)
{
    CRect rc = BitmapRect(pBitmap, x, y);
    if (!pDC->RectVisible(rc))
        return;

    CDC dcMem;
    dcMem.CreateCompatibleDC(pDC);
    CBitmap* pOldBitmap = dcMem.SelectObject(pBitmap);
    pDC->BitBlt(x, y, rc.Width(), rc.Height(), &dcMem, 0, 0, SRCCOPY);
    dcMem.SelectObject(pOldBitmap);
}

// The three numbers on the score panel. OnDraw copies the panel itself.
void CTetrisView::DrawScore(CDC* pDC, int nLines, long lPoints, int nLevel)
{
    if (!pDC->RectVisible(BitmapRect(&m_bmScore, SCORE_X, SCORE_Y)))
        return;

    CFont* pOldFont = pDC->SelectObject(&m_fontScore);
    pDC->SetTextColor(RGB(0, 0, 0));
    pDC->SetBkMode(TRANSPARENT);
    pDC->SetTextAlign(TA_RIGHT | TA_TOP);

    char sz[16];
    long al[3];
    al[0] = nLines;
    al[1] = lPoints;
    al[2] = nLevel;
    for (int i = 0; i < 3; i++)
    {
        wsprintf(sz, "%ld", al[i]);
        pDC->TextOut(SCORE_X + 192, SCORE_Y + 8 + 50 * i, sz, lstrlen(sz));
    }

    pDC->SelectObject(pOldFont);
}



/////////////////////////////////////////////////////////////////////////////
// CTetrisView diagnostics

#ifdef _DEBUG
void CTetrisView::AssertValid() const
{
    CView::AssertValid();
}

void CTetrisView::Dump(CDumpContext& dc) const
{
    CView::Dump(dc);
}

CTetrisDoc* CTetrisView::GetDocument() // non-debug version is inline
{
    ASSERT(m_pDocument->IsKindOf(RUNTIME_CLASS(CTetrisDoc)));
    return (CTetrisDoc*) m_pDocument;
}

#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CTetrisView message handlers

void CTetrisView::OnGameGrid()
{
    m_bGrid = !m_bGrid;
    InvalidateRect(BoardRect(), FALSE);
    SaveOptions();
}

void CTetrisView::OnUpdateGameGrid(CCmdUI* pCmdUI)
{
    pCmdUI->SetCheck(m_bGrid);
}

// The keys of the original. R is an accelerator for Grid, so it never
// arrives here.
void CTetrisView::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
    // While paused, all keys are passed on
    if (m_bPaused)
    {
        CView::OnKeyDown(nChar, nRepCnt, nFlags);
        return;
    }

    CTetrisDoc* pDoc = GetDocument();
    switch (nChar)
    {
    case VK_LEFT:
        pDoc->Move(-1);
        break;
    case VK_RIGHT:
        pDoc->Move(+1);
        break;
    case VK_SPACE:
        pDoc->Rotate();
        break;
    default:
        CView::OnKeyDown(nChar, nRepCnt, nFlags);
    }
}

// The clock of the game: one row down per tick. Stop at the end of the
// game, and go faster when the level changes. While paused, or while the
// picture of the original is shown, the ticks are ignored.
void CTetrisView::OnTimer(UINT nIDEvent)
{
    if (nIDEvent != ID_TIMER_DROP)
    {
        CView::OnTimer(nIDEvent);
        return;
    }

    if (m_bPaused || CSplashDlg::IsShown())
        return;

    CTetrisDoc* pDoc = GetDocument();
    pDoc->Drop();

    if (pDoc->IsGameOver())
    {
        KillTimer(ID_TIMER_DROP);
        EnterHighScore();
    }
    else if (pDoc->GetDropInterval() != m_nInterval)
    {
        m_nInterval = pDoc->GetDropInterval();
        SetTimer(ID_TIMER_DROP, m_nInterval, NULL);     // replaces the old one
    }
}

void CTetrisView::OnGamePause()
{
    if (!GetDocument()->IsGameOver())
        m_bPaused = !m_bPaused;
}

void CTetrisView::OnUpdateGamePause(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(!GetDocument()->IsGameOver());
    pCmdUI->SetCheck(m_bPaused);
}

// The status bar shows the text of an enabled field, and hides it
// otherwise.
void CTetrisView::OnUpdatePauseField(CCmdUI* pCmdUI)
{
    pCmdUI->Enable(m_bPaused);
}

// The player has turned to something else: another program, a dialog,
// or a message box. Before the first key, the game has not started yet.
void CTetrisView::OnKillFocus(CWnd* pNewWnd)
{
    CView::OnKillFocus(pNewWnd);
    if (m_bAutoPause && !m_bPaused && !CSplashDlg::IsShown())
        OnGamePause();
}

// Game Options. The dialog gets copies of the settings, and gives them
// back only if the player chooses OK.
void CTetrisView::OnGameOptions()
{
    CTetrisDoc* pDoc = GetDocument();

    COptionsDlg dlg;
    dlg.m_nStartLevel = pDoc->GetStartLevel();
    dlg.m_bGrid       = m_bGrid;
    dlg.m_bAutoPause  = m_bAutoPause;
    dlg.m_crBoard     = m_crBoard;
    if (dlg.DoModal() != IDOK)
        return;

    pDoc->SetStartLevel(dlg.m_nStartLevel);     // from the next game on
    m_bAutoPause = dlg.m_bAutoPause;
    if (dlg.m_bGrid != m_bGrid || dlg.m_crBoard != m_crBoard)
    {
        m_bGrid = dlg.m_bGrid;
        m_crBoard = dlg.m_crBoard;
        m_brBoard.DeleteObject();
        m_brBoard.CreateSolidBrush(m_crBoard);
        InvalidateRect(BoardRect(), FALSE);
    }
    SaveOptions();
}

// A colour needs 24 bits, too many for WriteProfileInt: write it as text.
void CTetrisView::SaveOptions()
{
    CWinApp* pApp = AfxGetApp();
    pApp->WriteProfileInt("Options", "Grid", m_bGrid);
    pApp->WriteProfileInt("Options", "AutoPause", m_bAutoPause);

    char sz[16];
    wsprintf(sz, "%ld", m_crBoard);
    pApp->WriteProfileString("Options", "BoardColor", sz);
}

/////////////////////////////////////////////////////////////////////////////
// The end of a game

// If the points are good enough, ask for a name, put the game into the
// table, and show it with the new entry selected.
void CTetrisView::EnterHighScore()
{
    CTetrisDoc* pDoc = GetDocument();
    CTetrisApp* pApp = (CTetrisApp*)AfxGetApp();
    if (!pApp->IsHighScore(pDoc->GetPoints()))
        return;

    // Paint GAME OVER now, before the dialog covers the window
    UpdateWindow();

    CNameDlg dlgName;
    dlgName.m_lPoints = pDoc->GetPoints();
    dlgName.m_strName = pApp->m_strLastName;
    if (dlgName.DoModal() != IDOK)
        return;
    pApp->m_strLastName = dlgName.m_strName;
    pApp->WriteProfileString("Options", "Name", dlgName.m_strName);

    CHighScoreDlg dlgScores;
    dlgScores.m_nSelect = pApp->AddHighScore(dlgName.m_strName,
        pDoc->GetPoints(), pDoc->GetLines(), pDoc->GetLevel());
    dlgScores.DoModal();
}
