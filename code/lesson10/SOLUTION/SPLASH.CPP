// splash.cpp : implementation file
//

#include "stdafx.h"
#include "tetris.h"
#include "splash.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CSplashDlg dialog

CSplashDlg* CSplashDlg::c_pSplash = NULL;

CSplashDlg::CSplashDlg(CWnd* pParent /*=NULL*/)
	: CDialog(CSplashDlg::IDD, pParent)
{
	//{{AFX_DATA_INIT(CSplashDlg)
		// NOTE: the ClassWizard will add member initialization here
	//}}AFX_DATA_INIT
	m_bmCopyright.LoadBitmap(IDB_COPYRIGHT);
}

void CSplashDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CSplashDlg)
		// NOTE: the ClassWizard will add DDX and DDV calls here
	//}}AFX_DATA_MAP
}

BEGIN_MESSAGE_MAP(CSplashDlg, CDialog)
	//{{AFX_MSG_MAP(CSplashDlg)
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// Showing and hiding

// Create the dialog, exactly as big as the picture, in the middle of
// its owner, the frame. The template has no WS_VISIBLE, so nothing
// appears before it is in its place.
void CSplashDlg::Show(CWnd* pOwner)
{
	if (c_pSplash != NULL)
		return;

	// Set before Create: from now on, the view must not pause when it
	// loses the focus
	c_pSplash = new CSplashDlg;
	if (!c_pSplash->Create(CSplashDlg::IDD, pOwner))
	{
		delete c_pSplash;   // no window, so no PostNcDestroy
		c_pSplash = NULL;
		return;
	}

	BITMAP bm;
	c_pSplash->m_bmCopyright.GetObject(sizeof(bm), &bm);
	c_pSplash->SetWindowPos(NULL, 0, 0, bm.bmWidth, bm.bmHeight,
	                        SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
	c_pSplash->CenterWindow();
	c_pSplash->ShowWindow(SW_SHOWNOACTIVATE);

	// CenterWindow has no flag like SWP_NOACTIVATE. Make sure that the
	// owner is the active window, with the keyboard focus in the view.
	pOwner->SetActiveWindow();
}

// A modeless dialog ends with DestroyWindow, not with EndDialog.
void CSplashDlg::Hide()
{
	if (c_pSplash != NULL)
		c_pSplash->DestroyWindow();
}

// The window is gone. The C++ object was made with new, so it deletes
// itself: nobody else knows when this happens.
void CSplashDlg::PostNcDestroy()
{
	c_pSplash = NULL;
	delete this;
}

/////////////////////////////////////////////////////////////////////////////
// CSplashDlg message handlers

// TRUE would let Windows put the focus on the first control. This
// dialog has none, and the focus must stay in the view.
BOOL CSplashDlg::OnInitDialog()
{
	CDialog::OnInitDialog();
	return FALSE;
}

// The dialog is exactly as big as the picture, with no frame, so the
// picture's own border is the dialog's border.
void CSplashDlg::OnPaint()
{
	CPaintDC dc(this);

	BITMAP bm;
	m_bmCopyright.GetObject(sizeof(bm), &bm);

	CDC dcMem;
	dcMem.CreateCompatibleDC(&dc);
	CBitmap* pOldBitmap = dcMem.SelectObject(&m_bmCopyright);
	dc.BitBlt(0, 0, bm.bmWidth, bm.bmHeight, &dcMem, 0, 0, SRCCOPY);
	dcMem.SelectObject(pOldBitmap);
}
