// splash.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CSplashDlg dialog: the picture of the original, shown at the start.
// It is modeless: the program goes on while it is on the screen.

class CSplashDlg : public CDialog
{
// Construction
public:
	CSplashDlg(CWnd* pParent = NULL);	// standard constructor

// Our own, not part of MFC: there is at most one picture at a time
	static void Show(CView* pView);     // over the board of this view
	static void Hide();
	static BOOL IsShown()
		{ return c_pSplash != NULL; }

// Dialog Data
	//{{AFX_DATA(CSplashDlg)
	enum { IDD = IDD_SPLASH };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

// Implementation
protected:
	static CSplashDlg* c_pSplash;       // the one on the screen, or NULL
	CBitmap m_bmCopyright;

	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	virtual void PostNcDestroy();

	// Generated message map functions
	//{{AFX_MSG(CSplashDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
