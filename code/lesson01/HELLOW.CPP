// hellow.cpp : A complete Windows 3.1 program, without MFC.
//
// Learn Visual C++ 1.0, Lesson 1.
// It registers a window class, creates one window, and runs a
// message loop until the window is closed.

#include <windows.h>

// The window procedure. Windows calls it, so it uses the Pascal
// calling convention, is a far function, and must be exported.
LRESULT CALLBACK _export MainWndProc(HWND hwnd, UINT msg,
                                     WPARAM wParam, LPARAM lParam);

static char szClassName[] = "HelloWClass";

/////////////////////////////////////////////////////////////////////////////
// WinMain: the entry point of every Windows program

int PASCAL WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                   LPSTR lpszCmdLine, int nCmdShow)
{
    // A window class is registered only once, by the first instance.
    // Later instances share it.
    if (hPrevInstance == NULL)
    {
        WNDCLASS wc;

        wc.style         = CS_HREDRAW | CS_VREDRAW;
        wc.lpfnWndProc   = MainWndProc;
        wc.cbClsExtra    = 0;
        wc.cbWndExtra    = 0;
        wc.hInstance     = hInstance;
        wc.hIcon         = LoadIcon(NULL, IDI_APPLICATION);
        wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
        wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
        wc.lpszMenuName  = NULL;
        wc.lpszClassName = szClassName;

        if (!RegisterClass(&wc))
            return FALSE;
    }

    HWND hwnd = CreateWindow(szClassName,          // window class
                             "Hello, Windows",     // caption
                             WS_OVERLAPPEDWINDOW,  // style
                             CW_USEDEFAULT,        // x
                             CW_USEDEFAULT,        // y
                             CW_USEDEFAULT,        // width
                             CW_USEDEFAULT,        // height
                             NULL,                 // parent window
                             NULL,                 // menu
                             hInstance,            // owner of the window
                             NULL);                // creation data
    if (hwnd == NULL)
        return FALSE;

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    // The message loop. GetMessage returns FALSE for WM_QUIT.
    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return msg.wParam;
}

/////////////////////////////////////////////////////////////////////////////
// MainWndProc: handles the messages for the main window

LRESULT CALLBACK _export MainWndProc(HWND hwnd, UINT msg,
                                     WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);

            RECT rect;
            GetClientRect(hwnd, &rect);
            DrawText(hdc, "Hello, Windows 3.1!", -1, &rect,
                     DT_SINGLELINE | DT_CENTER | DT_VCENTER);

            EndPaint(hwnd, &ps);
        }
        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    // Everything we do not handle goes to the default window procedure.
    return DefWindowProc(hwnd, msg, wParam, lParam);
}
