// memview.cpp : Shows where a Windows program keeps its code and data.
//
// Learn Visual C++ 1.0, Lesson 2.
// The window lists the segment registers, the sizes of pointers, and
// the addresses of code, global and local variables and of memory
// allocated in five different ways.

#include <windows.h>
#include <stdlib.h>

// Split any pointer into segment (selector) and offset. Casting to a
// far pointer first makes the compiler add the segment for near pointers.
#define SEG(p)  HIWORD((DWORD)(void FAR*)(p))
#define OFF(p)  LOWORD((DWORD)(void FAR*)(p))

LRESULT CALLBACK _export MainWndProc(HWND hwnd, UINT msg,
                                     WPARAM wParam, LPARAM lParam);

static char szClassName[] = "MemViewClass";

// Two global variables: one initialized, one not.
static char szGreeting[] = "Hello from the data segment";
static int  nCounter;

static HINSTANCE ghInstance;

/////////////////////////////////////////////////////////////////////////////
// WinMain

int PASCAL WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance,
                   LPSTR lpszCmdLine, int nCmdShow)
{
    ghInstance = hInstance;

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

    HWND hwnd = CreateWindow(szClassName, "Memory View", WS_OVERLAPPEDWINDOW,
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

/////////////////////////////////////////////////////////////////////////////
// Helper: write one line of text and move down by one line

static void PrintLine(HDC hdc, int& y, int cyLine, LPCSTR lpszText)
{
    TextOut(hdc, 8, y, lpszText, lstrlen(lpszText));
    y += cyLine;
}

/////////////////////////////////////////////////////////////////////////////
// MainWndProc

LRESULT CALLBACK _export MainWndProc(HWND hwnd, UINT msg,
                                     WPARAM wParam, LPARAM lParam)
{
    // Memory allocated when the window is created, freed when it is destroyed.
    static HLOCAL  hLocalFixed;
    static HLOCAL  hLocalMoveable;
    static HGLOBAL hGlobal;
    static char*   pMalloc;
    static char*   pNew;

    switch (msg)
    {
    case WM_CREATE:
        hLocalFixed    = LocalAlloc(LMEM_FIXED, 100);
        hLocalMoveable = LocalAlloc(LMEM_MOVEABLE, 100);
        hGlobal        = GlobalAlloc(GMEM_MOVEABLE, 4096);
        pMalloc        = (char*)malloc(100);
        pNew           = new char[100];
        return 0;

    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);

            // A font where all characters have the same width, so the
            // columns line up.
            SelectObject(hdc, GetStockObject(SYSTEM_FIXED_FONT));
            TEXTMETRIC tm;
            GetTextMetrics(hdc, &tm);
            int cyLine = tm.tmHeight + tm.tmExternalLeading;
            int y = 8;

            char szLine[128];
            int  nLocal = 0;

            // Read the segment registers with inline assembler.
            WORD wCS, wDS, wSS;
            _asm
            {
                mov wCS, cs
                mov wDS, ds
                mov wSS, ss
            }

            wsprintf(szLine, "Registers      CS=%04X  DS=%04X  SS=%04X",
                     wCS, wDS, wSS);
            PrintLine(hdc, y, cyLine, szLine);

            wsprintf(szLine, "hInstance      %04X", (WORD)ghInstance);
            PrintLine(hdc, y, cyLine, szLine);

            wsprintf(szLine, "Sizes          int %u, long %u, char* %u, "
                             "char FAR* %u, function pointer %u",
                     sizeof(int), sizeof(long), sizeof(char*),
                     sizeof(char FAR*), sizeof(void (*)(void)));
            PrintLine(hdc, y, cyLine, szLine);

            y += cyLine;
            PrintLine(hdc, y, cyLine, "What                 Address");

            FARPROC lpfn = (FARPROC)MainWndProc;
            wsprintf(szLine, "Code: MainWndProc    %04X:%04X",
                     HIWORD((DWORD)lpfn), LOWORD((DWORD)lpfn));
            PrintLine(hdc, y, cyLine, szLine);

            wsprintf(szLine, "Global: szGreeting   %04X:%04X",
                     SEG(szGreeting), OFF(szGreeting));
            PrintLine(hdc, y, cyLine, szLine);

            wsprintf(szLine, "Global: nCounter     %04X:%04X",
                     SEG(&nCounter), OFF(&nCounter));
            PrintLine(hdc, y, cyLine, szLine);

            const char* pszLiteral = "a string literal";
            wsprintf(szLine, "String literal       %04X:%04X",
                     SEG(pszLiteral), OFF(pszLiteral));
            PrintLine(hdc, y, cyLine, szLine);

            wsprintf(szLine, "Local: nLocal        %04X:%04X",
                     SEG(&nLocal), OFF(&nLocal));
            PrintLine(hdc, y, cyLine, szLine);

            wsprintf(szLine, "malloc               %04X:%04X",
                     SEG(pMalloc), OFF(pMalloc));
            PrintLine(hdc, y, cyLine, szLine);

            wsprintf(szLine, "new                  %04X:%04X",
                     SEG(pNew), OFF(pNew));
            PrintLine(hdc, y, cyLine, szLine);

            // A fixed local block: the handle is the address.
            char NEAR* pFixed = (char NEAR*)LocalLock(hLocalFixed);
            wsprintf(szLine, "LocalAlloc fixed     %04X:%04X  handle %04X",
                     SEG(pFixed), OFF(pFixed), (WORD)hLocalFixed);
            PrintLine(hdc, y, cyLine, szLine);
            LocalUnlock(hLocalFixed);

            // A moveable local block: the handle is not the address.
            char NEAR* pMoveable = (char NEAR*)LocalLock(hLocalMoveable);
            wsprintf(szLine, "LocalAlloc moveable  %04X:%04X  handle %04X",
                     SEG(pMoveable), OFF(pMoveable), (WORD)hLocalMoveable);
            PrintLine(hdc, y, cyLine, szLine);
            LocalUnlock(hLocalMoveable);

            // A moveable global block: it gets a selector of its own.
            char FAR* lpGlobal = (char FAR*)GlobalLock(hGlobal);
            wsprintf(szLine, "GlobalAlloc moveable %04X:%04X  handle %04X",
                     SEG(lpGlobal), OFF(lpGlobal), (WORD)hGlobal);
            PrintLine(hdc, y, cyLine, szLine);
            GlobalUnlock(hGlobal);

            // %s needs a far pointer. The cast makes one from the near
            // address of szGreeting. (Exercise 3: remove it.)
            y += cyLine;
            wsprintf(szLine, "The greeting says: %s", (LPSTR)szGreeting);
            PrintLine(hdc, y, cyLine, szLine);

            EndPaint(hwnd, &ps);
        }
        return 0;

    case WM_DESTROY:
        LocalFree(hLocalFixed);
        LocalFree(hLocalMoveable);
        GlobalFree(hGlobal);
        free(pMalloc);
        delete [] pNew;
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}
