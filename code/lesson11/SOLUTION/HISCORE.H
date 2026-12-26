// hiscore.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CHighScoreDlg dialog: the high score table of CTetrisApp

class CHighScoreDlg : public CDialog
{
// Construction
public:
	CHighScoreDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CHighScoreDlg)
	enum { IDD = IDD_HIGHSCORES };
	CListBox	m_lbScores;
	//}}AFX_DATA

	int m_nSelect;              // the entry to select, or -1 for none

// Implementation
protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support

	// Generated message map functions
	//{{AFX_MSG(CHighScoreDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnClear();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
