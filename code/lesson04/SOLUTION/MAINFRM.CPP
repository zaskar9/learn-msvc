// mainfrm.cpp : The main window, which draws the board.
//
// Learn Visual C++ 1.0, Lesson 4.
// The same picture as in Lesson 3, drawn with MFC's classes. The layout,
// the pieces and their colours come from the MS-DOS original, written in
// Turbo Pascal 6.0 in 1993.

#include <afxwin.h>
#include "resource.h"
#include "mainfrm.h"

/////////////////////////////////////////////////////////////////////////////
// Layout, in pixels of the client area

#define CELL        20                          // size of one cell
#define COLS        10                          // width of the board in cells
#define ROWS        15                          // height of the board in cells

#define BOARD_X     40                          // top left corner of the board
#define BOARD_Y     80
#define SCORE_X     (BOARD_X + COLS * CELL + 40)
#define SCORE_Y     BOARD_Y
#define CLIENT_CX   (SCORE_X + 200 + 40)        // size of the client area
#define CLIENT_CY   (BOARD_Y + ROWS * CELL + 40)

/////////////////////////////////////////////////////////////////////////////
// The seven pieces, in the notation of the original: for each of the
// four rotations, four cells as (x, y) digit pairs from 1 to 4.

struct PIECE
{
    char     szRot[4][9];
    COLORREF rgb;
    int      nPoints;
};

static PIECE aPieces[7] =
{
    { { "11122122", "11122122", "11122122", "11122122" }, RGB(192, 192, 192), 10 }, // O
    { { "11122223", "21311222", "11122223", "21311222" }, RGB(  0, 128, 128), 15 }, // S
    { { "13122221", "11212232", "13122221", "11212232" }, RGB(  0,   0, 128), 15 }, // Z
    { { "21311141", "12131114", "21311141", "12131114" }, RGB(128,   0,   0), 17 }, // I
    { { "11122213", "11213122", "21221223", "21122232" }, RGB(128, 128, 128), 12 }, // T
    { { "11121323", "11213112", "11212223", "12223132" }, RGB(  0, 255,   0), 13 }, // L
    { { "21221323", "11122232", "11211213", "11213132" }, RGB(  0, 128,   0), 13 }  // J
};

/////////////////////////////////////////////////////////////////////////////
// A position to draw: '.' is empty, '1' to '7' is a cell of that piece.

static char* aszBoard[ROWS] =
{
    "..........",
    "..........",
    "..........",
    "..........",
    "..........",
    "..........",
    "..........",
    "..........",
    "..........",
    "..........",
    "..........",
    "4.........",
    "4...5...11",
    "4..555.211",
    "466.33227."
};

// The falling piece: an L in its first rotation, near the top.
static int nFallingPiece = 5;
static int nFallingRot   = 0;
static int xFalling      = 4;
static int yFalling      = 2;

/////////////////////////////////////////////////////////////////////////////
// CMainFrame

BEGIN_MESSAGE_MAP(CMainFrame, CFrameWnd)
    ON_WM_PAINT()
    ON_COMMAND(IDM_EXIT, OnExit)
    ON_COMMAND(IDM_HOWTOPLAY, OnHowToPlay)
    ON_COMMAND(IDM_ABOUT, OnAbout)
END_MESSAGE_MAP()

CMainFrame::CMainFrame()
{
    // The GDI objects do not need the window, so they are made first.
    for (int i = 0; i < 7; i++)
        m_abrPiece[i].CreateSolidBrush(aPieces[i].rgb);

    m_bmTitle.LoadBitmap(IDB_TITLE);
    m_bmScore.LoadBitmap(IDB_SCORE);

    m_fontScore.CreateFont(-28, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                           ANSI_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                           PROOF_QUALITY, VARIABLE_PITCH | FF_SWISS, "Arial");

    // A window class with our cursor, background and icon. MFC makes up
    // its name and registers it, unless it exists already.
    CWinApp* pApp = AfxGetApp();
    const char* pszClass = AfxRegisterWndClass(0,
        pApp->LoadStandardCursor(IDC_ARROW),
        (HBRUSH)::GetStockObject(BLACK_BRUSH),
        pApp->LoadIcon(IDI_TETRIS));

    // A fixed size window with a client area of CLIENT_CX by CLIENT_CY.
    DWORD dwStyle = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    CRect rect(0, 0, CLIENT_CX, CLIENT_CY);
    ::AdjustWindowRect(rect, dwStyle, TRUE);

    // Create takes the position from left and top, and the size from the
    // differences. Moving the rectangle to CW_USEDEFAULT lets Windows
    // choose the position, as in Lesson 3.
    rect.OffsetRect(CW_USEDEFAULT - rect.left, CW_USEDEFAULT - rect.top);

    Create(pszClass, "Tetris", dwStyle, rect, NULL,
           MAKEINTRESOURCE(IDR_MAINMENU));
}

/////////////////////////////////////////////////////////////////////////////
// Drawing

// One cell: filled with the brush, with a black outline one pixel inside.
void CMainFrame::DrawCell(CDC* pDC, int col, int row, CBrush* pBrush)
{
    CRect rc(BOARD_X + col * CELL, BOARD_Y + row * CELL,
             BOARD_X + (col + 1) * CELL, BOARD_Y + (row + 1) * CELL);
    pDC->FillRect(rc, pBrush);

    CPen*   pOldPen   = (CPen*)pDC->SelectStockObject(BLACK_PEN);
    CBrush* pOldBrush = (CBrush*)pDC->SelectStockObject(NULL_BRUSH);
    rc.InflateRect(-1, -1);
    pDC->Rectangle(rc);
    pDC->SelectObject(pOldBrush);
    pDC->SelectObject(pOldPen);
}

// One rotation of a piece, with its top left corner at (col, row).
void CMainFrame::DrawPiece(CDC* pDC, int nPiece, int nRot, int col, int row)
{
    const char* psz = aPieces[nPiece].szRot[nRot];
    for (int i = 0; i < 4; i++)
    {
        int dx = psz[2 * i]     - '1';
        int dy = psz[2 * i + 1] - '1';
        DrawCell(pDC, col + dx, row + dy, &m_abrPiece[nPiece]);
    }
}

// The double white frame of the original, as one closed line.
void CMainFrame::DrawFrame(CDC* pDC)
{
    int l = BOARD_X;
    int t = BOARD_Y;
    int r = BOARD_X + COLS * CELL;
    int b = BOARD_Y + ROWS * CELL;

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

// Copy a bitmap to (x, y) at its own size.
void CMainFrame::DrawBitmap(CDC* pDC, CBitmap* pBitmap, int x, int y)
{
    BITMAP bm;
    if (!pBitmap->GetObject(sizeof(bm), &bm))
        return;

    CDC dcMem;
    dcMem.CreateCompatibleDC(pDC);
    CBitmap* pOldBitmap = dcMem.SelectObject(pBitmap);
    pDC->BitBlt(x, y, bm.bmWidth, bm.bmHeight, &dcMem, 0, 0, SRCCOPY);
    dcMem.SelectObject(pOldBitmap);
}                                   // ~CDC deletes the memory DC

// The score panel and its three numbers.
void CMainFrame::DrawScore(CDC* pDC, int nLines, int nPoints, int nLevel)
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
// Message handlers

void CMainFrame::OnPaint()
{
    CPaintDC dc(this);              // BeginPaint here, EndPaint in ~CPaintDC

    DrawBitmap(&dc, &m_bmTitle, (CLIENT_CX - 360) / 2, 10);
    DrawScore(&dc, 0, 0, 1);
    DrawFrame(&dc);

    for (int row = 0; row < ROWS; row++)
        for (int col = 0; col < COLS; col++)
        {
            char c = aszBoard[row][col];
            if (c != '.')
                DrawCell(&dc, col, row, &m_abrPiece[c - '1']);
        }

    DrawPiece(&dc, nFallingPiece, nFallingRot, xFalling, yFalling);
}

void CMainFrame::OnExit()
{
    SendMessage(WM_CLOSE);
}

void CMainFrame::OnHowToPlay()
{
    MessageBox("Arrow keys move the piece.\n"
               "The space bar rotates it.\n"
               "S switches the music on and off.",
               "How to Play", MB_OK | MB_ICONINFORMATION);
}

void CMainFrame::OnAbout()
{
    MessageBox("Professional Tetris for Windows\n"
               "(c) 1993-2026 by Michael Grossniklaus",
               "About Tetris", MB_OK | MB_ICONINFORMATION);
}
