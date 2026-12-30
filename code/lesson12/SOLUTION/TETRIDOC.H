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
	enum { MAX_LEVEL = 10 };

	// Hints for UpdateAllViews: what has changed
	enum { HINT_ALL = 0, HINT_PIECE = 1, HINT_BOARD = 2 };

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
	long GetPoints() const              // more than an int's 32767
		{ return m_lPoints; }
	int GetLevel() const
		{ return m_nLevel; }

	// The state of the game
	BOOL IsGameOver() const
		{ return m_bGameOver; }
	UINT GetDropInterval() const;       // milliseconds per row

	// The level a new game starts on, 1 to MAX_LEVEL
	int GetStartLevel() const
		{ return m_nStartLevel; }
	void SetStartLevel(int nLevel);     // also saves it

// Operations
public:
	// The player's moves, and the clock's. Each changes the game only
	// if the rules allow it, and then tells the views.
	void Move(int dx);                  // left (-1) or right (+1)
	void Rotate();
	void Drop();                        // one row down, or land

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

	// The rules of the original
	void GetCells(int nRot, int x, int y, CPoint aCells[4]) const;
	BOOL Fits(int nRot, int x, int y) const;    // Passt
	void NewPiece();                            // ElementWaehlen
	void PlacePiece();                          // Platziere
	int  RemoveLines();                         // EntferneZeilen
	BOOL IsTopRowTaken() const;                 // IstGameOver

	BYTE m_aBoard[ROWS][COLS];          // 0, or the piece number 1 to 7
	int  m_nPiece;                      // the falling piece, 1 to 7
	int  m_nRot;                        // its rotation, 0 to 3
	int  m_xPiece;                      // its top left corner in cells
	int  m_yPiece;
	int  m_nLines;
	long m_lPoints;
	int  m_nLevel;
	int  m_nStartLevel;                 // kept from game to game
	BOOL m_bGameOver;

// Generated message map functions
protected:
	//{{AFX_MSG(CTetrisDoc)
	afx_msg void OnUpdateFileSave(CCmdUI* pCmdUI);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
