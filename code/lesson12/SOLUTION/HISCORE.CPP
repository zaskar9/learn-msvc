// hiscore.cpp : implementation file
//

#include "stdafx.h"
#include "tetris.h"
#include "hiscore.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CHighScoreDlg dialog

CHighScoreDlg::CHighScoreDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CHighScoreDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CHighScoreDlg)
	//}}AFX_DATA_INIT
	m_nSelect = -1;
}

void CHighScoreDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CHighScoreDlg)
	DDX_Control(pDX, IDC_SCORES, m_lbScores);
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CHighScoreDlg, CDialog)
	//{{AFX_MSG_MAP(CHighScoreDlg)
	ON_BN_CLICKED(IDC_CLEAR, OnClear)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CHighScoreDlg message handlers

// One line per entry, with tabs between the columns. The list box has
// LBS_USETABSTOPS and no LBS_SORT, so the lines stay in this order.
BOOL CHighScoreDlg::OnInitDialog()
{
	CDialog::OnInitDialog();    // DDX_Control attaches m_lbScores here

	// Where the columns start, in dialog units from the left of the
	// list box: name, points, lines, level, date. The headings in the template
	// stand at the same places.
	int anTabs[5] = { 16, 100, 140, 170, 200 };
	m_lbScores.SetTabStops(5, anTabs);

	CTetrisApp* pApp = (CTetrisApp*)AfxGetApp();
	char sz[80];
	for (int i = 0; i < pApp->GetScoreCount(); i++)
	{
		const CHighScore* pScore = pApp->GetScore(i);
		// wsprintf needs far pointers for %s: the cast to LPCSTR makes
		// one from CString's near pointer in the medium model
		CString strDate = pScore->m_time.Format("%d.%m.%y");
		wsprintf(sz, "%d.\t%s\t%ld\t%d\t%d\t%s", i + 1,
		         (LPCSTR)pScore->m_strName, pScore->m_lPoints,
		         pScore->m_nLines, pScore->m_nLevel, (LPCSTR)strDate);
		m_lbScores.AddString(sz);
	}
	if (m_nSelect >= 0)
		m_lbScores.SetCurSel(m_nSelect);

	GetDlgItem(IDC_CLEAR)->EnableWindow(pApp->GetScoreCount() > 0);
	return TRUE;
}

void CHighScoreDlg::OnClear()
{
	if (AfxMessageBox("Clear the high score table?",
	                  MB_YESNO | MB_ICONQUESTION) != IDYES)
		return;
	((CTetrisApp*)AfxGetApp())->ClearHighScores();
	m_lbScores.ResetContent();

	// A disabled button must not keep the focus, or the keys no longer
	// reach the dialog
	GotoDlgCtrl(GetDlgItem(IDOK));
	GetDlgItem(IDC_CLEAR)->EnableWindow(FALSE);
}
