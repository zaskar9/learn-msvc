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

/////////////////////////////////////////////////////////////////////////////
// CTetrisDoc

IMPLEMENT_DYNCREATE(CTetrisDoc, CDocument)

BEGIN_MESSAGE_MAP(CTetrisDoc, CDocument)
	//{{AFX_MSG_MAP(CTetrisDoc)
	ON_UPDATE_COMMAND_UI(ID_FILE_SAVE, OnUpdateFileSave)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTetrisDoc construction/destruction

CTetrisDoc::CTetrisDoc()
{
	// Only once: in SDI, New Game reuses the document
	// The player can write anything into TETRIS.INI, so check it.
	m_nStartLevel = AfxGetApp()->GetProfileInt("Options", "StartLevel", 1);
	if (m_nStartLevel < 1 || m_nStartLevel > MAX_LEVEL)
		m_nStartLevel = 1;
}

CTetrisDoc::~CTetrisDoc()
{
}

BOOL CTetrisDoc::OnNewDocument()
{
	if (!CDocument::OnNewDocument())
		return FALSE;

	// An empty board, and the first piece
	for (int row = 0; row < ROWS; row++)
		for (int col = 0; col < COLS; col++)
			m_aBoard[row][col] = 0;
	m_bGameOver = FALSE;
	NewPiece();

	m_nLines  = 0;
	m_lPoints = 0;
	m_nLevel  = m_nStartLevel;
	return TRUE;
}

/////////////////////////////////////////////////////////////////////////////
// CTetrisDoc attributes

void CTetrisDoc::GetPieceCells(CPoint aCells[4]) const
{
	GetCells(m_nRot, m_xPiece, m_yPiece, aCells);
}

// The speed of the game: 11 ticks of the PC's clock per row on level 1,
// as in the original, and one tick less on every level after it.
UINT CTetrisDoc::GetDropInterval() const
{
	return (12 - m_nLevel) * 55;
}

/////////////////////////////////////////////////////////////////////////////
// CTetrisDoc rules

// The four cells the falling piece would cover in rotation nRot, with
// its top left corner at (x, y).
void CTetrisDoc::GetCells(int nRot, int x, int y, CPoint aCells[4]) const
{
	const char* psz = aszShapes[m_nPiece - 1][nRot];
	for (int i = 0; i < 4; i++)
	{
		aCells[i].x = x + psz[2 * i]     - '1';
		aCells[i].y = y + psz[2 * i + 1] - '1';
	}
}

// Passt and TestePos: does the falling piece fit there? All four cells
// must be on the board and empty.
BOOL CTetrisDoc::Fits(int nRot, int x, int y) const
{
	CPoint aCells[4];
	GetCells(nRot, x, y, aCells);
	for (int i = 0; i < 4; i++)
	{
		int col = aCells[i].x;
		int row = aCells[i].y;
		if (col < 0 || col >= COLS || row >= ROWS || m_aBoard[row][col] != 0)
			return FALSE;
	}
	return TRUE;
}

// ElementWaehlen, and the start position of the original's main loop.
// If the new piece does not fit, the game is over.
void CTetrisDoc::NewPiece()
{
	m_nPiece = rand() % NUM_PIECES + 1;
	m_nRot   = 0;
	m_xPiece = 4;
	m_yPiece = 0;
	if (!Fits(m_nRot, m_xPiece, m_yPiece))
		m_bGameOver = TRUE;
}

// Platziere: the falling piece becomes part of the board.
void CTetrisDoc::PlacePiece()
{
	CPoint aCells[4];
	GetPieceCells(aCells);
	for (int i = 0; i < 4; i++)
		m_aBoard[aCells[i].y][aCells[i].x] = (BYTE)m_nPiece;
}

// EntferneZeilen, without the drawing: remove all full rows, move the
// rows above them down, and return how many were removed.
int CTetrisDoc::RemoveLines()
{
	// In Visual C++ 1.0, a variable declared in a for statement lives
	// until the end of the enclosing block. Two such loops directly in
	// one block would declare col twice, so declare them once here.
	int row, col, r;
	int nRemoved = 0;

	for (row = 0; row < ROWS; row++)
	{
		BOOL bFull = TRUE;
		for (col = 0; col < COLS; col++)
			if (m_aBoard[row][col] == 0)
				bFull = FALSE;
		if (!bFull)
			continue;

		for (r = row; r > 0; r--)
			for (col = 0; col < COLS; col++)
				m_aBoard[r][col] = m_aBoard[r - 1][col];
		for (col = 0; col < COLS; col++)
			m_aBoard[0][col] = 0;
		nRemoved++;
	}
	return nRemoved;
}

// IstGameOver: is any cell of the top row taken?
BOOL CTetrisDoc::IsTopRowTaken() const
{
	for (int col = 0; col < COLS; col++)
		if (m_aBoard[0][col] != 0)
			return TRUE;
	return FALSE;
}

/////////////////////////////////////////////////////////////////////////////
// CTetrisDoc operations

void CTetrisDoc::Move(int dx)
{
	if (m_bGameOver || !Fits(m_nRot, m_xPiece + dx, m_yPiece))
		return;
	m_xPiece += dx;
	UpdateAllViews(NULL, HINT_PIECE);
}

void CTetrisDoc::Rotate()
{
	int nRot = (m_nRot + 1) % 4;
	if (m_bGameOver || !Fits(nRot, m_xPiece, m_yPiece))
		return;
	m_nRot = nRot;
	UpdateAllViews(NULL, HINT_PIECE);
}

// One tick of the game: the piece falls one row. If it cannot, it lands:
// full rows are removed, the score grows, and the next piece starts.
void CTetrisDoc::Drop()
{
	if (m_bGameOver)
		return;

	if (Fits(m_nRot, m_xPiece, m_yPiece + 1))
	{
		m_yPiece++;
		UpdateAllViews(NULL, HINT_PIECE);
		return;
	}

	PlacePiece();
	int nLines = RemoveLines();

	// The points of the original for the piece, and new ones for the
	// lines: 100 per line, times the level
	m_lPoints += anPoints[m_nPiece - 1] + 100 * nLines * m_nLevel;
	m_nLines  += nLines;

	// A new level every 10 lines, from the start level on
	m_nLevel = m_nStartLevel + m_nLines / 10;
	if (m_nLevel > MAX_LEVEL)
		m_nLevel = MAX_LEVEL;

	if (IsTopRowTaken())
		m_bGameOver = TRUE;
	else
		NewPiece();
	UpdateAllViews(NULL, HINT_BOARD);
}

/////////////////////////////////////////////////////////////////////////////
// CTetrisDoc serialization

// "T1", the first two bytes of a saved game. MFC writes no schema number
// for a document.
static const WORD wSignature = 0x3154;

void CTetrisDoc::Serialize(CArchive& ar)
{
	int row, col;
	if (ar.IsStoring())
	{
		ar << wSignature;
		for (row = 0; row < ROWS; row++)
			for (col = 0; col < COLS; col++)
				ar << m_aBoard[row][col];
		ar << (WORD)m_nPiece << (WORD)m_nRot
		   << (WORD)m_xPiece << (WORD)m_yPiece;
		ar << (WORD)m_nLines << m_lPoints
		   << (WORD)m_nLevel << (WORD)m_nStartLevel;
	}
	else
	{
		// Tell MFC that the running game is untouched. That is true
		// until the whole file has been read.
		SetModifiedFlag(FALSE);

		WORD w;
		ar >> w;
		if (w != wSignature)
			AfxThrowArchiveException(CArchiveException::badSchema);

		BYTE aBoard[ROWS][COLS];
		for (row = 0; row < ROWS; row++)
			for (col = 0; col < COLS; col++)
				ar >> aBoard[row][col];

		WORD wPiece, wRot, wX, wY, wLines, wLevel, wStartLevel;
		long lPoints;
		ar >> wPiece >> wRot >> wX >> wY;
		ar >> wLines >> lPoints >> wLevel >> wStartLevel;

		// No error: now replace the game
		memcpy(m_aBoard, aBoard, sizeof(m_aBoard));
		m_nPiece      = wPiece;
		m_nRot        = wRot;
		m_xPiece      = wX;
		m_yPiece      = wY;
		m_nLines      = wLines;
		m_lPoints     = lPoints;
		m_nLevel      = wLevel;
		m_nStartLevel = wStartLevel;
		m_bGameOver   = FALSE;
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

void CTetrisDoc::SetStartLevel(int nLevel)
{
	m_nStartLevel = nLevel;
	AfxGetApp()->WriteProfileInt("Options", "StartLevel", nLevel);
}

// A game that is over cannot be saved
void CTetrisDoc::OnUpdateFileSave(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(!m_bGameOver);
}
