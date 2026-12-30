// mainfrm.cpp : implementation of the CMainFrame class
//

#include "stdafx.h"
#include "tetris.h"

#include "mainfrm.h"

#ifdef _DEBUG
#undef THIS_FILE
static char BASED_CODE THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CMainFrame

IMPLEMENT_DYNCREATE(CMainFrame, CFrameWnd)

BEGIN_MESSAGE_MAP(CMainFrame, CFrameWnd)
	//{{AFX_MSG_MAP(CMainFrame)
	ON_WM_CREATE()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// The contents of the bars

// Toolbar buttons, in the order of the pictures in TOOLBAR.BMP
static UINT BASED_CODE anButtons[] =
{
	ID_FILE_NEW,
	ID_FILE_OPEN,
	ID_FILE_SAVE,
		ID_SEPARATOR,
	ID_GAME_PAUSE,
	ID_GAME_GRID
};

static UINT BASED_CODE anIndicators[] =
{
	ID_SEPARATOR,           // the message field
	ID_INDICATOR_PAUSE
};

/////////////////////////////////////////////////////////////////////////////
// CMainFrame construction/destruction

CMainFrame::CMainFrame()
{
}

CMainFrame::~CMainFrame()
{
}

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	// A fixed size window with a client area of CLIENT_CX by CLIENT_CY.
	// Leaving out FWS_ADDTOTITLE keeps the document name out of the title.
	cs.style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;

	CRect rect(0, 0, CLIENT_CX, CLIENT_CY);
	::AdjustWindowRect(rect, cs.style, TRUE);
	cs.cx = rect.Width();
	cs.cy = rect.Height();

	return CFrameWnd::PreCreateWindow(cs);
}


/////////////////////////////////////////////////////////////////////////////
// CMainFrame diagnostics

#ifdef _DEBUG
void CMainFrame::AssertValid() const
{
	CFrameWnd::AssertValid();
}

void CMainFrame::Dump(CDumpContext& dc) const
{
	CFrameWnd::Dump(dc);
}

#endif //_DEBUG

/////////////////////////////////////////////////////////////////////////////
// CMainFrame message handlers

int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	if (!m_wndToolBar.Create(this) ||
	    !m_wndToolBar.LoadBitmap(IDB_TOOLBAR) ||
	    !m_wndToolBar.SetButtons(anButtons,
	        sizeof(anButtons) / sizeof(UINT)))
		return -1;

	if (!m_wndStatusBar.Create(this) ||
	    !m_wndStatusBar.SetIndicators(anIndicators,
	        sizeof(anIndicators) / sizeof(UINT)))
		return -1;

	FitWindow();
	CenterWindow();
	return 0;
}

// The client area must hold the board and both bars. The bars know their
// height only after a layout.
void CMainFrame::FitWindow()
{
	RecalcLayout();

	CRect rcToolBar, rcStatusBar;
	m_wndToolBar.GetWindowRect(rcToolBar);
	m_wndStatusBar.GetWindowRect(rcStatusBar);

	CRect rect(0, 0, CLIENT_CX,
	           CLIENT_CY + rcToolBar.Height() + rcStatusBar.Height());
	::AdjustWindowRect(rect, GetStyle(), TRUE);
	SetWindowPos(NULL, 0, 0, rect.Width(), rect.Height(),
	             SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
}
