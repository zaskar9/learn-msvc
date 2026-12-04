// tetris.cpp : The application object.
//
// Learn Visual C++ 1.0, Lesson 4.
// MFC's WinMain calls InitInstance, which creates the main window, and
// then runs the message loop until the main window is destroyed.

#include <afxwin.h>
#include "tetris.h"
#include "mainfrm.h"

/////////////////////////////////////////////////////////////////////////////
// The one and only application object. It is constructed before WinMain
// runs, like every global object.

CTetrisApp theApp;

/////////////////////////////////////////////////////////////////////////////
// CTetrisApp

BOOL CTetrisApp::InitInstance()
{
    // The frame window deletes itself when it is destroyed, so it must
    // live on the heap. Its constructor creates the window.
    m_pMainWnd = new CMainFrame;
    m_pMainWnd->ShowWindow(m_nCmdShow);
    m_pMainWnd->UpdateWindow();
    return TRUE;
}
