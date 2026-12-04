// mainfrm.cpp : The main window, which draws the board.
//
// Learn Visual C++ 1.0, Lesson 4.
// This file contains the data of the 1993 MS-DOS original, as in
// Lesson 3. Everything else you write yourself, step by step, as the
// lesson describes. Look for the TODO comments.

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

// TODO (step 3): the message map. In step 5, add the menu commands.

// TODO (step 2): the constructor. It registers a window class with the
// icon and a black background, and creates a window of fixed size with
// the menu. In steps 3 and 4, it also creates the GDI objects.

// TODO (steps 3 and 4): the drawing helpers

// TODO (step 3): OnPaint

// TODO (step 5): the handlers for Exit, How to Play and About
