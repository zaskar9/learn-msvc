// splash.cpp : implementation file
//

#include "stdafx.h"
#include "tetris.h"
#include "tetridoc.h"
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

// Create the dialog, and show it in the middle of the board, where the
// original put it. The template has no WS_VISIBLE, so nothing appears
// before it is in its place, and SW_SHOWNOACTIVATE leaves the keyboard
// focus in the view.
void CSplashDlg::Show(CView* pView)
{
	if (c_pSplash != NULL)
		return;

	CSplashDlg* pSplash = new CSplashDlg;
	if (!pSplash->Create(CSplashDlg::IDD, pView->GetParentFrame()))
	{
		delete pSplash;     // no window, so no PostNcDestroy
		return;
	}
	c_pSplash = pSplash;

	BITMAP bm;
	pSplash->m_bmCopyright.GetObject(sizeof(bm), &bm);
	CPoint pt(BOARD_X + (CTetrisDoc::COLS * CELL - bm.bmWidth) / 2,
	          BOARD_Y + (CTetrisDoc::ROWS * CELL - bm.bmHeight) / 2);
	pView->ClientToScreen(&pt);
	pSplash->SetWindowPos(NULL, pt.x, pt.y, bm.bmWidth, bm.bmHeight,
	                      SWP_NOZORDER | SWP_NOACTIVATE);
	pSplash->ShowWindow(SW_SHOWNOACTIVATE);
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
