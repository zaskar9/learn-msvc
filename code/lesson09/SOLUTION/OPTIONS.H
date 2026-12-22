// options.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// COptionsDlg dialog: Game Options

class COptionsDlg : public CDialog
{
// Construction
public:
	COptionsDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(COptionsDlg)
	enum { IDD = IDD_OPTIONS };
	int		m_nStartLevel;
	BOOL	m_bGrid;
	BOOL	m_bAutoPause;
	//}}AFX_DATA

	// Not the value of a control: the Colour button sets it
	COLORREF m_crBoard;

// Implementation
protected:
	CBrush m_brSample;          // paints the sample of the board colour

	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support

	// Generated message map functions
	//{{AFX_MSG(COptionsDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnColor();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
