// tetridoc.cpp : implementation of the CTetrisDoc class
//

#include "stdafx.h"
#include "tetris.h"

#include "tetridoc.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

#include <stdlib.h>

/////////////////////////////////////////////////////////////////////////////
// The rules of the 1993 original: the shape of each piece in its four
// rotations, as (x, y) digit pairs from 1 to 4, and the points it earns.
// The pieces are numbered 1 to 7, in the order of ElementWaehlen.

static const char* aszShapes[CTetrisDoc::NUM_PIECES][4] =
{
	{ "11122122", "11122122", "11122122", "11122122" },     // 1: O
	{ "11122223", "21311222", "11122223", "21311222" },     // 2: S
	{ "13122221", "11212232", "13122221", "11212232" },     // 3: Z
	{ "21311141", "12131114", "21311141", "12131114" },     // 4: I
	{ "11122213", "11213122", "21221223", "21122232" },     // 5: T
	{ "11121323", "11213112", "11212223", "12223132" },     // 6: L
	{ "21221323", "11122232", "11211213", "11213132" }      // 7: J
};

static const int anPoints[CTetrisDoc::NUM_PIECES] =
	{ 10, 15, 15, 17, 12, 13, 13 };

// A test position, until the game can play: '.' is empty, '1' to '7'
// is a cell of that piece.
static const char* aszTestBoard[CTetrisDoc::ROWS] =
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

/////////////////////////////////////////////////////////////////////////////
// CTetrisDoc

IMPLEMENT_DYNCREATE(CTetrisDoc, CDocument)

BEGIN_MESSAGE_MAP(CTetrisDoc, CDocument)
	//{{AFX_MSG_MAP(CTetrisDoc)
	ON_COMMAND(ID_GAME_NEXTPIECE, OnGameNextpiece)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTetrisDoc construction/destruction

CTetrisDoc::CTetrisDoc()
{
}

CTetrisDoc::~CTetrisDoc()
{
}

BOOL CTetrisDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// The test position
	for (int row = 0; row < ROWS; row++)
		for (int col = 0; col < COLS; col++)
		{
			char c = aszTestBoard[row][col];
			m_aBoard[row][col] = (BYTE)(c == '.' ? 0 : c - '0');
		}

	// A random piece in its first rotation, as ElementWaehlen chose it
	m_nPiece = rand() % NUM_PIECES + 1;
	m_nRot   = 0;
	m_xPiece = 4;
	m_yPiece = 2;

	m_nLines  = 0;
	m_nPoints = 0;
	m_nLevel  = 1;
	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CTetrisDoc attributes

void CTetrisDoc::GetPieceCells(CPoint aCells[4]) const
{
	const char* psz = aszShapes[m_nPiece - 1][m_nRot];
	for (int i = 0; i < 4; i++)
	{
		aCells[i].x = m_xPiece + psz[2 * i]     - '1';
		aCells[i].y = m_yPiece + psz[2 * i + 1] - '1';
	}
}

/////////////////////////////////////////////////////////////////////////////
// CTetrisDoc serialization

void CTetrisDoc::Serialize(CArchive& ar)
{
	if (ar.IsStoring())
	{
	}
	else
	{
	}
}


/////////////////////////////////////////////////////////////////////////////
// CTetrisDoc diagnostics

#ifdef _DEBUG
void CTetrisDoc::AssertValid() const
{
	CDocument::AssertValid();
}

void CTetrisDoc::Dump(CDumpContext& dc) const
{
	CDocument::Dump(dc);
}

#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CTetrisDoc commands

// A test command until Lesson 8: the next of the seven pieces, so that
// you can look at each of them.
void CTetrisDoc::OnGameNextpiece()
{
	m_nPiece = m_nPiece % NUM_PIECES + 1;
	m_nRot   = 0;
	UpdateAllViews(NULL, HINT_PIECE);   // only the falling piece changed
}
