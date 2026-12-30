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


	LoadHighScores();
	m_strLastName = GetProfileString("Options", "Name");

	// create a new (empty) document
	OnFileNew();

	// The picture of the original, until a key is pressed
	CSplashDlg::Show(m_pMainWnd);

	if (m_lpCmdLine[0] != '\0')
	{
	}

	return TRUE;
}

// The end of the program. The table is in the file already.
int CTetrisApp::ExitInstance()
{
	RemoveScores();
	return CWinApp::ExitInstance();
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
	return GetScoreCount() < NUM_SCORES ||
	       lPoints > GetScore(NUM_SCORES - 1)->m_lPoints;
}

// Insert a game at its place, and return the place, 0 to 9 (or -1 if the
// points are too few). An equal score goes below the older one.
int CTetrisApp::AddHighScore(const CString& strName, long lPoints,
                             int nLines, int nLevel)
{
	int i = 0;
	while (i < GetScoreCount() && GetScore(i)->m_lPoints >= lPoints)
		i++;
	if (i == NUM_SCORES)
		return -1;

	m_aScores.InsertAt(i, new CHighScore(strName, lPoints, nLines, nLevel));
	if (GetScoreCount() > NUM_SCORES)
	{
		// The last one falls out. The array only forgets its pointer.
		delete m_aScores[NUM_SCORES];
		m_aScores.RemoveAt(NUM_SCORES);
	}

	SaveHighScores();
	return i;
}

// The Clear button: empty the table, in memory and in the file.
void CTetrisApp::ClearHighScores()
{
	RemoveScores();
	SaveHighScores();
}

// The array holds pointers. Delete the objects first, then the pointers.
void CTetrisApp::RemoveScores()
{
	for (int i = 0; i < m_aScores.GetSize(); i++)
		delete m_aScores[i];
	m_aScores.RemoveAll();
}

/////////////////////////////////////////////////////////////////////////////
// The file of the high score table

// TETRIS.SCO, beside TETRIS.EXE
CString CTetrisApp::GetScoreFile() const
{
	char szPath[_MAX_PATH];
	GetModuleFileName(m_hInstance, szPath, sizeof(szPath));

	CString strPath = szPath;
	return strPath.Left(strPath.ReverseFind('.')) + ".SCO";
}

void CTetrisApp::LoadHighScores()
{
	CString strFile = GetScoreFile();
	CFile file;
	if (!file.Open(strFile, CFile::modeRead | CFile::shareDenyWrite))
		return;                     // no file yet: an empty table

	CArchive ar(&file, CArchive::load | CArchive::bNoFlushOnDelete);
	TRY
	{
		m_aScores.Serialize(ar);
		ar.Close();
		file.Close();
	}
	CATCH_ALL(e)
	{
		// The array may be half full, with NULL for the entries that
		// were not read
		file.Abort();
		RemoveScores();
		AfxMessageBox("The high score table cannot be read.\n"
		              "Tetris starts with an empty one.",
		              MB_OK | MB_ICONEXCLAMATION);
	}
	END_CATCH_ALL
}

void CTetrisApp::SaveHighScores()
{
	// Write a new file first, so that the old one stays until all is well
	CString strFile = GetScoreFile();
	CString strTemp = strFile.Left(strFile.ReverseFind('.')) + ".$$$";
	CFile file;
	CFileException fe;
	if (!file.Open(strTemp, CFile::modeCreate | CFile::modeWrite |
	               CFile::shareExclusive, &fe))
	{
		AfxMessageBox("The high score table cannot be saved.",
		              MB_OK | MB_ICONEXCLAMATION);
		return;
	}

	CArchive ar(&file, CArchive::store | CArchive::bNoFlushOnDelete);
	TRY
	{
		m_aScores.Serialize(ar);
		ar.Close();                 // writes what is still in the buffer
		file.Close();

		CFileStatus status;
		if (CFile::GetStatus(strFile, status))
			CFile::Remove(strFile);
		CFile::Rename(strTemp, strFile);
	}
	CATCH_ALL(e)
	{
		file.Abort();
		AfxMessageBox("The high score table cannot be saved.",
		              MB_OK | MB_ICONEXCLAMATION);
	}
	END_CATCH_ALL
}
