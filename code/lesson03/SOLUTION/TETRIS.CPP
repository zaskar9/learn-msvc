// tetris.cpp : A static Tetris board, drawn with GDI.
//
// Learn Visual C++ 1.0, Lesson 3.
// The layout, the pieces and their colours come from the MS-DOS
// original, written in Turbo Pascal 6.0 in 1993.

#include <windows.h>
#include "resource.h"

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
// Global objects

static char      szClassName[] = "TetrisLesson3";
static HINSTANCE ghInstance;

static HBRUSH  ahbrPiece[7];        // one brush per piece colour
static HFONT   hfontScore;          // the font for the numbers
static HBITMAP hbmTitle;            // the TETRIS title
static HBITMAP hbmScore;            // the Lines / Points / Level panel

LRESULT CALLBACK _export MainWndProc(HWND hwnd, UINT msg,
                                     WPARAM wParam, LPARAM lParam);

/////////////////////////////////////////////////////////////////////////////
// WinMain

int PASCAL WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                   LPSTR lpszCmdLine, int nCmdShow)
{
    ghInstance = hInstance;

    if (hPrevInstance == NULL)
    {
        WNDCLASS wc;

        wc.style         = 0;
        wc.lpfnWndProc   = MainWndProc;
        wc.cbClsExtra    = 0;
        wc.cbWndExtra    = 0;
        wc.hInstance     = hInstance;
        wc.hIcon         = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_TETRIS));
        wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
        wc.lpszMenuName  = MAKEINTRESOURCE(IDR_MAINMENU);
        wc.lpszClassName = szClassName;

        if (!RegisterClass(&wc))
            return FALSE;
    }

    // A window that cannot be resized, with a client area of exactly
    // CLIENT_CX by CLIENT_CY pixels. AdjustWindowRect adds the size of
    // the caption, the border and the menu bar.
    DWORD dwStyle = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT rect;
    SetRect(&rect, 0, 0, CLIENT_CX, CLIENT_CY);
    AdjustWindowRect(&rect, dwStyle, TRUE);

    HWND hwnd = CreateWindow(szClassName, "Tetris", dwStyle,
                             CW_USEDEFAULT, CW_USEDEFAULT,
                             rect.right - rect.left, rect.bottom - rect.top,
                             NULL, NULL, hInstance, NULL);
    if (hwnd == NULL)
        return FALSE;

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return msg.wParam;
}

/////////////////////////////////////////////////////////////////////////////
// Drawing helpers

// One cell: a filled square with a black outline one pixel inside it,
// like ElementZeichnen in the original.
static void DrawCell(HDC hdc, int col, int row, HBRUSH hbr)
{
    RECT rc;
    rc.left   = BOARD_X + col * CELL;
    rc.top    = BOARD_Y + row * CELL;
    rc.right  = rc.left + CELL;
    rc.bottom = rc.top + CELL;
    FillRect(hdc, &rc, hbr);

    HPEN   hpenOld = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));
    HBRUSH hbrOld  = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
    Rectangle(hdc, rc.left + 1, rc.top + 1, rc.right - 1, rc.bottom - 1);
    SelectObject(hdc, hbrOld);
    SelectObject(hdc, hpenOld);
}

// A piece: decode the four (x, y) pairs of one rotation.
static void DrawPiece(HDC hdc, int nPiece, int nRot, int col, int row)
{
    const char* psz = aPieces[nPiece].szRot[nRot];
    for (int i = 0; i < 4; i++)
    {
        int dx = psz[2 * i]     - '1';
        int dy = psz[2 * i + 1] - '1';
        DrawCell(hdc, col + dx, row + dy, ahbrPiece[nPiece]);
    }
}

// The double white frame around the board, open at the top,
// like TetrisFeld in the original.
static void DrawFrame(HDC hdc)
{
    int l = BOARD_X;
    int t = BOARD_Y;
    int r = BOARD_X + COLS * CELL;
    int b = BOARD_Y + ROWS * CELL;

    HPEN hpenOld = (HPEN)SelectObject(hdc, GetStockObject(WHITE_PEN));

    // One closed line: down the inside, across the bottom, up the
    // inside on the right, over the right cap, down the outside, across
    // the bottom, up the outside on the left, and over the left cap back
    // to the start. LineTo leaves out each end point, but the next line
    // starts there, and the last one ends at the first point.
    MoveTo(hdc, l - 1, t);
    LineTo(hdc, l - 1, b);
    LineTo(hdc, r + 1, b);
    LineTo(hdc, r + 1, t);
    LineTo(hdc, r + 3, t);
    LineTo(hdc, r + 3, b + 2);
    LineTo(hdc, l - 3, b + 2);
    LineTo(hdc, l - 3, t);
    LineTo(hdc, l - 1, t);

    SelectObject(hdc, hpenOld);
}

// Copy a bitmap to the screen, at its own size.
static void DrawBitmap(HDC hdc, HBITMAP hbm, int x, int y)
{
    BITMAP bm;
    GetObject(hbm, sizeof(bm), &bm);

    HDC hdcMem = CreateCompatibleDC(hdc);
    HBITMAP hbmOld = (HBITMAP)SelectObject(hdcMem, hbm);
    BitBlt(hdc, x, y, bm.bmWidth, bm.bmHeight, hdcMem, 0, 0, SRCCOPY);
    SelectObject(hdcMem, hbmOld);
    DeleteDC(hdcMem);
}

// The score panel with three numbers, right-aligned in the yellow boxes.
static void DrawScore(HDC hdc, int nLines, int nPoints, int nLevel)
{
    DrawBitmap(hdc, hbmScore, SCORE_X, SCORE_Y);

    HFONT hfontOld = (HFONT)SelectObject(hdc, hfontScore);
    SetTextColor(hdc, RGB(0, 0, 0));
    SetBkMode(hdc, TRANSPARENT);
    SetTextAlign(hdc, TA_RIGHT | TA_TOP);

    char sz[16];
    int  an[3];
    an[0] = nLines;
    an[1] = nPoints;
    an[2] = nLevel;
    for (int i = 0; i < 3; i++)
    {
        wsprintf(sz, "%d", an[i]);
        TextOut(hdc, SCORE_X + 192, SCORE_Y + 8 + 50 * i, sz, lstrlen(sz));
    }

    SelectObject(hdc, hfontOld);
}

/////////////////////////////////////////////////////////////////////////////
// MainWndProc

LRESULT CALLBACK _export MainWndProc(HWND hwnd, UINT msg,
                                     WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_CREATE:
        {
            for (int i = 0; i < 7; i++)
                ahbrPiece[i] = CreateSolidBrush(aPieces[i].rgb);

            hfontScore = CreateFont(-28, 0, 0, 0, FW_NORMAL,
                                    FALSE, FALSE, FALSE, ANSI_CHARSET,
                                    OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                                    PROOF_QUALITY, VARIABLE_PITCH | FF_SWISS,
                                    "Arial");

            hbmTitle = LoadBitmap(ghInstance, MAKEINTRESOURCE(IDB_TITLE));
            hbmScore = LoadBitmap(ghInstance, MAKEINTRESOURCE(IDB_SCORE));
        }
        return 0;

    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);

            DrawBitmap(hdc, hbmTitle, (CLIENT_CX - 360) / 2, 10);
            DrawFrame(hdc);

            for (int row = 0; row < ROWS; row++)
                for (int col = 0; col < COLS; col++)
                {
                    char c = aszBoard[row][col];
                    if (c != '.')
                        DrawCell(hdc, col, row, ahbrPiece[c - '1']);
                }

            DrawPiece(hdc, nFallingPiece, nFallingRot, xFalling, yFalling);
            DrawScore(hdc, 0, 0, 1);

            EndPaint(hwnd, &ps);
        }
        return 0;

    case WM_COMMAND:
        switch (wParam)
        {
        case IDM_EXIT:
            SendMessage(hwnd, WM_CLOSE, 0, 0);
            return 0;

        case IDM_ABOUT:
            MessageBox(hwnd,
                       "Tetris for Windows\n\n"
                       "Based on Professional Tetris for MS-DOS,\n"
                       "Copyright 1993 by Michael Grossniklaus, Basel",
                       "About Tetris", MB_OK | MB_ICONINFORMATION);
            return 0;
        }
        break;

    case WM_DESTROY:
        {
            for (int i = 0; i < 7; i++)
                DeleteObject(ahbrPiece[i]);
            DeleteObject(hfontScore);
            DeleteObject(hbmTitle);
            DeleteObject(hbmScore);
            PostQuitMessage(0);
        }
        return 0;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}
