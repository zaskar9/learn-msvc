// namedlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CNameDlg dialog: the name for a new entry in the high score table

class CNameDlg : public CDialog
{
// Construction
public:
	CNameDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CNameDlg)
	enum { IDD = IDD_NAME };
	CString	m_strName;
	//}}AFX_DATA

	long m_lPoints;             // shown in the message, not edited

// Implementation
protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support

	// Generated message map functions
	//{{AFX_MSG(CNameDlg)
	virtual BOOL OnInitDialog();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};
