// namedlg.cpp : implementation file
//

#include "stdafx.h"
#include "tetris.h"
#include "namedlg.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CNameDlg dialog

CNameDlg::CNameDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CNameDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CNameDlg)
	m_strName = "";
	//}}AFX_DATA_INIT
	m_lPoints = 0;
}

// Rejects an empty name. A function of our own, not part of MFC.
static void DDV_NotEmpty(CDataExchange* pDX, const CString& str)
{
	if (pDX->m_bSaveAndValidate && str.IsEmpty())
	{
		AfxMessageBox("Please enter a name.", MB_OK | MB_ICONEXCLAMATION);
		pDX->Fail();
	}
}

void CNameDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CNameDlg)
	DDX_Text(pDX, IDC_NAME, m_strName);
	DDV_MaxChars(pDX, m_strName, 20);
	//}}AFX_DATA_MAP
	DDV_NotEmpty(pDX, m_strName);
}

BEGIN_MESSAGE_MAP(CNameDlg, CDialog)
	//{{AFX_MSG_MAP(CNameDlg)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CNameDlg message handlers

// A static text has no value for DDX, so the message with the points is
// set here, after CDialog::OnInitDialog has filled the edit field.
BOOL CNameDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	char sz[80];
	wsprintf(sz, "%ld points: a place among the best!", m_lPoints);
	SetDlgItemText(IDC_MESSAGE, sz);

	return TRUE;    // the focus goes to the first control, the name
}
