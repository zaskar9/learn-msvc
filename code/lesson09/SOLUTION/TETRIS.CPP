// tetris.cpp : Defines the class behaviors for the application.
//

#include "stdafx.h"
#include "tetris.h"

#include "mainfrm.h"
#include "tetridoc.h"
#include "tetrivw.h"
#include "splash.h"
#include "hiscore.h"

#include <stdlib.h>

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CTetrisApp

BEGIN_MESSAGE_MAP(CTetrisApp, CWinApp)
	//{{AFX_MSG_MAP(CTetrisApp)
	ON_COMMAND(ID_APP_ABOUT, OnAppAbout)
	ON_COMMAND(ID_HELP_HOWTOPLAY, OnHelpHowtoplay)
	ON_COMMAND(ID_GAME_HIGHSCORES, OnGameHighscores)
	//}}AFX_MSG_MAP
	// Standard file based document commands
	ON_COMMAND(ID_FILE_NEW, CWinApp::OnFileNew)
	ON_COMMAND(ID_FILE_OPEN, CWinApp::OnFileOpen)
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CTetrisApp construction

CTetrisApp::CTetrisApp()
{
	m_nScores = 0;
}

/////////////////////////////////////////////////////////////////////////////
// The one and only CTetrisApp object

CTetrisApp NEAR theApp;

/////////////////////////////////////////////////////////////////////////////
// CTetrisApp initialization

BOOL CTetrisApp::InitInstance()
{
	// Standard initialization

	SetDialogBkColor();        // set dialog background color to gray
	LoadStdProfileSettings();  // Load standard INI file options (including MRU)

	// Seed the random numbers, as Randomize did in the original
	srand((unsigned)GetTickCount());

	// Register document templates

	AddDocTemplate(new CSingleDocTemplate(IDR_MAINFRAME,
			RUNTIME_CLASS(CTetrisDoc),
			RUNTIME_CLASS(CMainFrame),     // main SDI frame window
			RUNTIME_CLASS(CTetrisView)));


	// create a new (empty) document
	OnFileNew();

	// The picture of the original, over the board, until a key is pressed
	CSplashDlg::Show(((CFrameWnd*)m_pMainWnd)->GetActiveView());

	if (m_lpCmdLine[0] != '\0')
	{
	}

	return TRUE;
}

// Every message passes here before it is dispatched. While the picture
// of the original is shown, the first key or click only removes it, as
// the original waited for a key.
BOOL CTetrisApp::PreTranslateMessage(MSG* pMsg)
{
	if (CSplashDlg::IsShown())
	{
		switch (pMsg->message)
		{
		case WM_KEYDOWN:
		case WM_SYSKEYDOWN:
		case WM_LBUTTONDOWN:
		case WM_RBUTTONDOWN:
		case WM_NCLBUTTONDOWN:
		case WM_NCRBUTTONDOWN:
			CSplashDlg::Hide();
			return TRUE;            // swallowed
		}
	}
	return CWinApp::PreTranslateMessage(pMsg);
}

/////////////////////////////////////////////////////////////////////////////
// CAboutDlg dialog used for App About

class CAboutDlg : public CDialog
{
public:
	CAboutDlg();

// Dialog Data
	//{{AFX_DATA(CAboutDlg)
	enum { IDD = IDD_ABOUTBOX };
	//}}AFX_DATA

// Implementation
protected:
	CBitmap m_bmCopyright;      // the picture of the original
	CRect   m_rcPicture;        // where it goes, in client coordinates

	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//{{AFX_MSG(CAboutDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialog(CAboutDlg::IDD)
{
	//{{AFX_DATA_INIT(CAboutDlg)
	//}}AFX_DATA_INIT
	m_bmCopyright.LoadBitmap(IDB_COPYRIGHT);
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CAboutDlg)
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
	//{{AFX_MSG_MAP(CAboutDlg)
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

// The frame IDC_PICTURE in the template only marks the place of the
// picture, in dialog units. Take its place in pixels, and hide it.
BOOL CAboutDlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	CWnd* pFrame = GetDlgItem(IDC_PICTURE);
	pFrame->GetWindowRect(m_rcPicture);
	ScreenToClient(m_rcPicture);
	pFrame->ShowWindow(SW_HIDE);

	return TRUE;    // Windows sets the focus to the first control
}

// The picture, at its own size, in the middle of the frame's place.
// The controls are windows of their own and paint themselves.
void CAboutDlg::OnPaint()
{
	CPaintDC dc(this);

	BITMAP bm;
	m_bmCopyright.GetObject(sizeof(bm), &bm);
	int x = m_rcPicture.left + (m_rcPicture.Width()  - bm.bmWidth)  / 2;
	int y = m_rcPicture.top  + (m_rcPicture.Height() - bm.bmHeight) / 2;

	CDC dcMem;
	dcMem.CreateCompatibleDC(&dc);
	CBitmap* pOldBitmap = dcMem.SelectObject(&m_bmCopyright);
	dc.BitBlt(x, y, bm.bmWidth, bm.bmHeight, &dcMem, 0, 0, SRCCOPY);
	dcMem.SelectObject(pOldBitmap);
}

// App command to run the dialog
void CTetrisApp::OnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}

/////////////////////////////////////////////////////////////////////////////
// CTetrisApp commands

void CTetrisApp::OnHelpHowtoplay()
{
	// The application has no window of its own, so it uses AfxMessageBox.
	// The caption is the application's name, AFX_IDS_APP_TITLE.
	AfxMessageBox("The left and right arrow keys move the piece.\n"
	              "The space bar rotates it.\n"
	              "P pauses the game, R switches the grid on and off.",
	              MB_OK | MB_ICONINFORMATION);
}

// Game High Scores: the table, without a new entry
void CTetrisApp::OnGameHighscores()
{
	CHighScoreDlg dlg;
	dlg.DoModal();
}

/////////////////////////////////////////////////////////////////////////////
// The high score table

// Is a game with these points good enough for the table?
BOOL CTetrisApp::IsHighScore(long lPoints) const
{
	if (lPoints <= 0)
		return FALSE;
	return m_nScores < NUM_SCORES ||
	       lPoints > m_aScores[NUM_SCORES - 1].lPoints;
}

// Insert a game at its place, and return the place, 0 to 9 (or -1 if the
// points are too few). An equal score goes below the older one.
int CTetrisApp::AddHighScore(const CString& strName, long lPoints,
                             int nLines, int nLevel)
{
	int i = 0;
	while (i < m_nScores && m_aScores[i].lPoints >= lPoints)
		i++;
	if (i == NUM_SCORES)
		return -1;

	if (m_nScores < NUM_SCORES)
		m_nScores++;
	for (int j = m_nScores - 1; j > i; j--)     // the last one falls out
		m_aScores[j] = m_aScores[j - 1];

	m_aScores[i].strName = strName;
	m_aScores[i].lPoints = lPoints;
	m_aScores[i].nLines  = nLines;
	m_aScores[i].nLevel  = nLevel;
	return i;
}
