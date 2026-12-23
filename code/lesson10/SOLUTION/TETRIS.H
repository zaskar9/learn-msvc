// tetris.h : main header file for the TETRIS application
//

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "resource.h"		// main symbols

/////////////////////////////////////////////////////////////////////////////
// Layout of the window, in pixels of the client area

#define CELL        20                          // size of one cell
#define BOARD_X     40                          // top left corner of the board
#define BOARD_Y     80
#define SCORE_X     (BOARD_X + 10 * CELL + 40)  // the board is 10 cells wide
#define SCORE_Y     BOARD_Y
#define GAMEOVER_X  SCORE_X                     // below the score, as in
#define GAMEOVER_Y  (SCORE_Y + 175)             // the original
#define CLIENT_CX   (SCORE_X + 200 + 40)        // size of the client area
#define CLIENT_CY   (BOARD_Y + 15 * CELL + 40)  // the board is 15 cells high

/////////////////////////////////////////////////////////////////////////////
// One entry of the high score table

struct HIGHSCORE
{
	CString strName;
	long    lPoints;
	int     nLines;
	int     nLevel;
};

/////////////////////////////////////////////////////////////////////////////
// CTetrisApp:
// See tetris.cpp for the implementation of this class
//

class CTetrisApp : public CWinApp
{
public:
	CTetrisApp();

// Overrides
	virtual BOOL InitInstance();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

// The high score table: the ten best games since the program started
	enum { NUM_SCORES = 10 };
	int GetScoreCount() const
		{ return m_nScores; }
	const HIGHSCORE& GetScore(int i) const
		{ return m_aScores[i]; }
	BOOL IsHighScore(long lPoints) const;
	int  AddHighScore(const CString& strName, long lPoints, int nLines, int nLevel);

// Implementation
protected:
	HIGHSCORE m_aScores[NUM_SCORES];    // best first
	int       m_nScores;                // entries in use, 0 to 10

public:
	//{{AFX_MSG(CTetrisApp)
	afx_msg void OnAppAbout();
	afx_msg void OnHelpHowtoplay();
	afx_msg void OnGameHighscores();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////
