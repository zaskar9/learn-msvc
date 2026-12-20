// tetrivw.cpp : implementation of the CTetrisView class
//

#include "stdafx.h"
#include "tetris.h"

#include "tetridoc.h"
#include "tetrivw.h"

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
    //}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTetrisView construction/destruction

CTetrisView::CTetrisView()
{
    m_bGrid = FALSE;

    for (int i = 0; i < CTetrisDoc::NUM_PIECES; i++)
        m_abrPiece[i].CreateSolidBrush(argbPiece[i]);

    m_bmTitle.LoadBitmap(IDB_TITLE);
    m_bmScore.LoadBitmap(IDB_SCORE);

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

/////////////////////////////////////////////////////////////////////////////
// CTetrisView drawing

void CTetrisView::OnDraw(CDC* pDC)
{
    CTetrisDoc* pDoc = GetDocument();

    DrawBitmap(pDC, &m_bmTitle, (CLIENT_CX - 360) / 2, 10);
    DrawScore(pDC, pDoc->GetLines(), pDoc->GetPoints(), pDoc->GetLevel());
    DrawFrame(pDC);
    if (m_bGrid)
        DrawGrid(pDC);

    for (int row = 0; row < CTetrisDoc::ROWS; row++)
        for (int col = 0; col < CTetrisDoc::COLS; col++)
        {
            int nPiece = pDoc->GetCell(col, row);
            if (nPiece != 0)
                DrawCell(pDC, col, row, nPiece);
        }

    CPoint aCells[4];
    pDoc->GetPieceCells(aCells);
    for (int i = 0; i < 4; i++)
        DrawCell(pDC, aCells[i].x, aCells[i].y, pDoc->GetPiece());
}

// One cell: filled with the piece's colour, with a black outline one
// pixel inside.
void CTetrisView::DrawCell(CDC* pDC, int col, int row, int nPiece)
{
    CRect rc(BOARD_X + col * CELL, BOARD_Y + row * CELL,
             BOARD_X + (col + 1) * CELL, BOARD_Y + (row + 1) * CELL);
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

// Copy a bitmap to (x, y) at its own size.
void CTetrisView::DrawBitmap(CDC* pDC, CBitmap* pBitmap, int x, int y)
{
    BITMAP bm;
    if (!pBitmap->GetObject(sizeof(bm), &bm))
        return;

    CDC dcMem;
    dcMem.CreateCompatibleDC(pDC);
    CBitmap* pOldBitmap = dcMem.SelectObject(pBitmap);
    pDC->BitBlt(x, y, bm.bmWidth, bm.bmHeight, &dcMem, 0, 0, SRCCOPY);
    dcMem.SelectObject(pOldBitmap);
}

// The score panel and its three numbers.
void CTetrisView::DrawScore(CDC* pDC, int nLines, int nPoints, int nLevel)
{
    DrawBitmap(pDC, &m_bmScore, SCORE_X, SCORE_Y);

    CFont* pOldFont = pDC->SelectObject(&m_fontScore);
    pDC->SetTextColor(RGB(0, 0, 0));
    pDC->SetBkMode(TRANSPARENT);
    pDC->SetTextAlign(TA_RIGHT | TA_TOP);

    char sz[16];
    int  an[3];
    an[0] = nLines;
    an[1] = nPoints;
    an[2] = nLevel;
    for (int i = 0; i < 3; i++)
    {
        wsprintf(sz, "%d", an[i]);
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
    Invalidate();
}

void CTetrisView::OnUpdateGameGrid(CCmdUI* pCmdUI)
{
    pCmdUI->SetCheck(m_bGrid);
}
