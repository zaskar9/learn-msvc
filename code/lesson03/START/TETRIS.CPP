// tetris.cpp : Start version for Lesson 3.
//
// Learn Visual C++ 1.0, Lesson 3.
// This file contains the data of the 1993 MS-DOS original and the
// framework from Lesson 1. Everything else you write yourself, step by
// step, as the lesson describes. Look for the TODO comments.

#include <windows.h>
// TODO (step 6): include the resource header that App Studio writes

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

// TODO (steps 3, 7 and 8): the brushes, the font and the bitmaps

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
        wc.hIcon         = LoadIcon(NULL, IDI_APPLICATION);   // TODO (step 6)
        wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
        wc.lpszMenuName  = NULL;                              // TODO (step 6)
        wc.lpszClassName = szClassName;

        if (!RegisterClass(&wc))
            return FALSE;
    }

    // TODO (step 2): a fixed-size window with a client area of exactly
    // CLIENT_CX by CLIENT_CY pixels
    HWND hwnd = CreateWindow(szClassName, "Tetris", WS_OVERLAPPEDWINDOW,
                             CW_USEDEFAULT, CW_USEDEFAULT,
                             CW_USEDEFAULT, CW_USEDEFAULT,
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
// TODO (steps 3, 4, 5, 7 and 8): drawing helpers

/////////////////////////////////////////////////////////////////////////////
// MainWndProc

LRESULT CALLBACK _export MainWndProc(HWND hwnd, UINT msg,
                                     WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_CREATE:
        // TODO (steps 3, 7 and 8): create the GDI objects
        return 0;

    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);

            // TODO (steps 3, 4, 5, 7 and 8): draw everything

            EndPaint(hwnd, &ps);
        }
        return 0;

    // TODO (step 6): handle the menu commands

    case WM_DESTROY:
        // TODO (steps 3, 7 and 8): delete the GDI objects
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}
