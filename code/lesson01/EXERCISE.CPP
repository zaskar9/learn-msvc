// exercise.cpp : Lesson 1 with the solutions to all three exercises.
//
// Learn Visual C++ 1.0, Lesson 1.
// To try it, remove HELLOW.CPP from the project with Project > Edit,
// add this file instead, and rebuild.

#include <windows.h>

LRESULT CALLBACK _export MainWndProc(HWND hwnd, UINT msg,
                                     WPARAM wParam, LPARAM lParam);

static char szClassName[] = "HelloWClass";

int PASCAL WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                   LPSTR lpszCmdLine, int nCmdShow)
{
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

    // Exercise 3: tell the first instance from later ones.
    const char* pszCaption = (hPrevInstance == NULL)
                             ? "Hello, Windows (first instance)"
                             : "Hello, Windows (another instance)";

    HWND hwnd = CreateWindow(szClassName, pszCaption, WS_OVERLAPPEDWINDOW,
                             CW_USEDEFAULT, CW_USEDEFAULT,
                             CW_USEDEFAULT, CW_USEDEFAULT,
                             NULL, NULL, hInstance, NULL);
    if (hwnd == NULL)
        return FALSE;

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return msg.wParam;
}

LRESULT CALLBACK _export MainWndProc(HWND hwnd, UINT msg,
                                     WPARAM wParam, LPARAM lParam)
{
    // Exercise 1: a click counter. A static variable keeps its value
    // between calls. (All windows of this instance share it.)
    static int nClicks = 0;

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

    case WM_LBUTTONDOWN:
        {
            // Exercise 1: report the click position and count.
            // For mouse messages, lParam holds x in the low word
            // and y in the high word.
            char szText[80];
            nClicks++;
            wsprintf(szText, "Click number %d at x = %d, y = %d",
                     nClicks, LOWORD(lParam), HIWORD(lParam));
            MessageBox(hwnd, szText, "Hello, Windows", MB_OK | MB_ICONINFORMATION);
        }
        return 0;

    case WM_RBUTTONDOWN:
        {
            // Exercise 2: a handler that does not return for 5 seconds.
            // While it runs, no other Windows program gets any messages.
            DWORD dwStart = GetTickCount();
            while (GetTickCount() - dwStart < 5000)
                ;
        }
        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}
