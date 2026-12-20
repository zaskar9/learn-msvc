// tetridoc.h : interface of the CTetrisDoc class
//
/////////////////////////////////////////////////////////////////////////////

class CTetrisDoc : public CDocument
{
protected: // create from serialization only
	CTetrisDoc();
	DECLARE_DYNCREATE(CTetrisDoc)

// Attributes
public:
	enum { COLS = 10, ROWS = 15 };      // size of the board in cells
	enum { NUM_PIECES = 7 };            // pieces are numbered 1 to 7

	// Hints for UpdateAllViews: what has changed
	enum { HINT_ALL = 0, HINT_PIECE = 1 };

	// What is on the board: 0 for an empty cell, or the number of the
	// piece that left it there
	int GetCell(int col, int row) const
		{ return m_aBoard[row][col]; }

	// The falling piece and the four cells it covers
	int GetPiece() const
		{ return m_nPiece; }
	void GetPieceCells(CPoint aCells[4]) const;

	// The score
	int GetLines() const
		{ return m_nLines; }
	int GetPoints() const
		{ return m_nPoints; }
	int GetLevel() const
		{ return m_nLevel; }

// Operations
public:

// Implementation
public:
	virtual ~CTetrisDoc();
	virtual void Serialize(CArchive& ar);	// overridden for document i/o
#ifdef _DEBUG
	virtual	void AssertValid() const;
	virtual	void Dump(CDumpContext& dc) const;
#endif
protected:
	virtual	BOOL	OnNewDocument();

	BYTE m_aBoard[ROWS][COLS];          // 0, or the piece number 1 to 7
	int  m_nPiece;                      // the falling piece, 1 to 7
	int  m_nRot;                        // its rotation, 0 to 3
	int  m_xPiece;                      // its top left corner in cells
	int  m_yPiece;
	int  m_nLines;
	int  m_nPoints;
	int  m_nLevel;

// Generated message map functions
protected:
	//{{AFX_MSG(CTetrisDoc)
	afx_msg void OnGameNextpiece();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
