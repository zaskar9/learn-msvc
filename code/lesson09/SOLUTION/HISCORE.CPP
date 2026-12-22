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
	// list box: name, points, lines, level. The headings in the template
	// stand at the same places.
	int anTabs[4] = { 16, 100, 140, 170 };
	m_lbScores.SetTabStops(4, anTabs);

	CTetrisApp* pApp = (CTetrisApp*)AfxGetApp();
	char sz[80];
	for (int i = 0; i < pApp->GetScoreCount(); i++)
	{
		const HIGHSCORE& hs = pApp->GetScore(i);
		// wsprintf needs far pointers for %s: the cast to LPCSTR makes
		// one from CString's near pointer in the medium model
		wsprintf(sz, "%d.\t%s\t%ld\t%d\t%d", i + 1, (LPCSTR)hs.strName,
		         hs.lPoints, hs.nLines, hs.nLevel);
		m_lbScores.AddString(sz);
	}
	if (m_nSelect >= 0)
		m_lbScores.SetCurSel(m_nSelect);

	return TRUE;
}
