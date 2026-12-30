// tetrivw.h : interface of the CTetrisView class
//
/////////////////////////////////////////////////////////////////////////////

class CTetrisView : public CView
{
protected: // create from serialization only
	CTetrisView();
	DECLARE_DYNCREATE(CTetrisView)

// Attributes
public:
	CTetrisDoc* GetDocument();

// Operations
public:

// Implementation
public:
	virtual ~CTetrisView();
	virtual void OnDraw(CDC* pDC);  // overridden to draw this view
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
	virtual void OnInitialUpdate();

	enum { ID_TIMER_DROP = 1 };         // the view's only timer
	UINT    m_nInterval;    // its interval in milliseconds

	BOOL    m_bGrid;        // draw the grid, as R did in the original
	BOOL    m_bPaused;      // the timer's ticks are ignored
	BOOL    m_bAutoPause;   // pause when the view loses the focus
	COLORREF m_crBoard;     // the colour of the empty board
	CBrush  m_brBoard;      // a brush of that colour
	CRect   m_rcPiece;      // where the falling piece was last drawn
	CBitmap m_bmBoard;      // the board, off-screen

	// GDI objects. Their destructors delete them.
	CBrush  m_abrPiece[CTetrisDoc::NUM_PIECES];    // [0] for piece 1
	CBitmap m_bmTitle;
	CBitmap m_bmScore;
	CBitmap m_bmGameOver;
	CFont   m_fontScore;

	// Where things are, in client coordinates
	CRect BoardRect();
	CRect CellRect(int col, int row);
	CRect PieceRect();
	CRect BitmapRect(CBitmap* pBitmap, int x, int y);

	// Drawing helpers
	void DrawBoard(CDC* pDC);
	void DrawCell(CDC* pDC, int col, int row, int nPiece);
	void DrawFrame(CDC* pDC);
	void DrawGrid(CDC* pDC);
	void DrawBitmap(CDC* pDC, CBitmap* pBitmap, int x, int y);
	void DrawScore(CDC* pDC, int nLines, long lPoints, int nLevel);

	// The end of a game: a new entry in the high score table
	void EnterHighScore();

	// The options in TETRIS.INI
	void SaveOptions();

// Generated message map functions
protected:
	//{{AFX_MSG(CTetrisView)
	afx_msg void OnGameGrid();
	afx_msg void OnUpdateGameGrid(CCmdUI* pCmdUI);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnTimer(UINT nIDEvent);
	afx_msg void OnGamePause();
	afx_msg void OnUpdateGamePause(CCmdUI* pCmdUI);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg void OnGameOptions();
	//}}AFX_MSG
	afx_msg void OnUpdatePauseField(CCmdUI* pCmdUI);
	DECLARE_MESSAGE_MAP()
};

#ifndef _DEBUG	// debug version in tetrivw.cpp
inline CTetrisDoc* CTetrisView::GetDocument()
   { return (CTetrisDoc*) m_pDocument; }
#endif

/////////////////////////////////////////////////////////////////////////////
