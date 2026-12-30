/**
 * The Win16 API functions used in the course, as declared in the
 * Windows 3.1 SDK. One source for the Api boxes in the lessons and for
 * the reference page.
 *
 * All functions are WINAPI (_far _pascal) unless noted. Descriptions are
 * HTML, because they are rendered with set:html.
 */

export interface ApiParam {
	name: string;
	text: string;
}

export interface ApiEntry {
	name: string;
	/** 'mfc' for MFC classes and members, otherwise the Windows API. */
	lib?: 'mfc';
	group: string;
	lesson: number;
	proto: string;
	desc: string;
	params?: ApiParam[];
}

export const groups = [
	'Windows and the message loop',
	'Messages',
	'Device contexts and painting',
	'Lines and shapes',
	'GDI objects',
	'Text and fonts',
	'Bitmaps',
	'Resources',
	'Memory',
	'Strings and other helpers',
];

export const api: ApiEntry[] = [
	// Windows and the message loop
	{
		name: 'RegisterClass',
		group: 'Windows and the message loop',
		lesson: 1,
		proto: 'ATOM RegisterClass(const WNDCLASS FAR* lpwc);',
		desc: 'Registers a window class: its window procedure, icon, cursor, background brush and menu. Returns 0 on failure. On Win16 a class is shared by all instances, so only the first instance registers it.',
	},
	{
		name: 'CreateWindow',
		group: 'Windows and the message loop',
		lesson: 1,
		proto: `HWND CreateWindow(LPCSTR lpszClassName, LPCSTR lpszWindowName,
                  DWORD dwStyle, int x, int y,
                  int nWidth, int nHeight, HWND hwndParent,
                  HMENU hmenu, HINSTANCE hinst, void FAR* lpvParam);`,
		desc: 'Creates a window of a registered class. The size is that of the <em>whole</em> window, including border, caption and menu. <code>CW_USEDEFAULT</code> lets Windows choose the position. Sends <code>WM_CREATE</code> before it returns.',
	},
	{
		name: 'ShowWindow',
		group: 'Windows and the message loop',
		lesson: 1,
		proto: 'BOOL ShowWindow(HWND hwnd, int nCmdShow);',
		desc: 'Shows, hides, minimizes or maximizes a window. The first call passes the <code>nCmdShow</code> of <code>WinMain</code>.',
	},
	{
		name: 'UpdateWindow',
		group: 'Windows and the message loop',
		lesson: 1,
		proto: 'void UpdateWindow(HWND hwnd);',
		desc: 'Sends <code>WM_PAINT</code> right away if part of the window is invalid, instead of waiting for the message queue to become empty.',
	},
	{
		name: 'DestroyWindow',
		group: 'Windows and the message loop',
		lesson: 1,
		proto: 'BOOL DestroyWindow(HWND hwnd);',
		desc: 'Destroys a window. Sends <code>WM_DESTROY</code>. <code>DefWindowProc</code> calls it when it receives <code>WM_CLOSE</code>.',
	},
	{
		name: 'GetClientRect',
		group: 'Windows and the message loop',
		lesson: 1,
		proto: 'void GetClientRect(HWND hwnd, RECT FAR* lprc);',
		desc: 'Gets the size of the client area. <code>left</code> and <code>top</code> are always 0, so <code>right</code> and <code>bottom</code> are the width and height.',
	},
	{
		name: 'AdjustWindowRect',
		group: 'Windows and the message loop',
		lesson: 3,
		proto: 'void AdjustWindowRect(RECT FAR* lprc, DWORD dwStyle, BOOL fMenu);',
		desc: 'Enlarges a rectangle of client area size to the size of the whole window, for a given window style and with or without a menu bar. Pass the result to <code>CreateWindow</code> as <code>right - left</code> and <code>bottom - top</code>.',
	},

	// Messages
	{
		name: 'GetMessage',
		group: 'Messages',
		lesson: 1,
		proto: 'BOOL GetMessage(MSG FAR* lpmsg, HWND hwnd, UINT uMsgFilterMin, UINT uMsgFilterMax);',
		desc: 'Takes the next message from the queue and waits if there is none. Returns <code>FALSE</code> for <code>WM_QUIT</code>, which ends the message loop. Pass <code>NULL, 0, 0</code> to get all messages.',
	},
	{
		name: 'TranslateMessage',
		group: 'Messages',
		lesson: 1,
		proto: 'BOOL TranslateMessage(const MSG FAR* lpmsg);',
		desc: 'Turns key presses (<code>WM_KEYDOWN</code>) into character messages (<code>WM_CHAR</code>) and posts them.',
	},
	{
		name: 'DispatchMessage',
		group: 'Messages',
		lesson: 1,
		proto: 'LONG DispatchMessage(const MSG FAR* lpmsg);',
		desc: 'Calls the window procedure of the window the message is for.',
	},
	{
		name: 'DefWindowProc',
		group: 'Messages',
		lesson: 1,
		proto: 'LRESULT DefWindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);',
		desc: 'The default handling for every message a window procedure does not handle itself.',
	},
	{
		name: 'PostQuitMessage',
		group: 'Messages',
		lesson: 1,
		proto: 'void PostQuitMessage(int nExitCode);',
		desc: 'Posts <code>WM_QUIT</code>, so that the message loop ends. Called in <code>WM_DESTROY</code> of the main window.',
	},
	{
		name: 'SendMessage',
		group: 'Messages',
		lesson: 1,
		proto: 'LRESULT SendMessage(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);',
		desc: 'Calls the window procedure directly and returns its result. The message does not go through the queue.',
	},
	{
		name: 'PostMessage',
		group: 'Messages',
		lesson: 1,
		proto: 'BOOL PostMessage(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);',
		desc: 'Puts a message into the queue and returns at once.',
	},

	// Device contexts and painting
	{
		name: 'BeginPaint',
		group: 'Device contexts and painting',
		lesson: 1,
		proto: 'HDC BeginPaint(HWND hwnd, PAINTSTRUCT FAR* lpps);',
		desc: 'Gets the device context for <code>WM_PAINT</code> and marks the window valid again. Every attribute of the device context starts at its default.',
	},
	{
		name: 'EndPaint',
		group: 'Device contexts and painting',
		lesson: 1,
		proto: 'void EndPaint(HWND hwnd, const PAINTSTRUCT FAR* lpps);',
		desc: 'Gives back the device context of <code>BeginPaint</code>. Restore the objects you selected before you call it.',
	},
	{
		name: 'GetDC',
		group: 'Device contexts and painting',
		lesson: 1,
		proto: 'HDC GetDC(HWND hwnd);',
		desc: 'Gets a device context for the client area outside of <code>WM_PAINT</code>. Windows 3.1 has only five for all programs, so give it back in the same message.',
	},
	{
		name: 'ReleaseDC',
		group: 'Device contexts and painting',
		lesson: 1,
		proto: 'int ReleaseDC(HWND hwnd, HDC hdc);',
		desc: 'Gives back a device context of <code>GetDC</code>.',
	},

	// Lines and shapes
	{
		name: 'MoveTo',
		group: 'Lines and shapes',
		lesson: 3,
		proto: 'DWORD MoveTo(HDC hdc, int x, int y);',
		desc: 'Sets the current position. Returns the old one, with x in the low word and y in the high word. Win32 replaced it with <code>MoveToEx</code>.',
	},
	{
		name: 'LineTo',
		group: 'Lines and shapes',
		lesson: 3,
		proto: 'BOOL LineTo(HDC hdc, int x, int y);',
		desc: 'Draws a line with the current pen from the current position to (x, y), <em>without</em> the end point, and makes (x, y) the current position. A chain of <code>LineTo</code> calls draws a connected polyline.',
	},
	{
		name: 'Rectangle',
		group: 'Lines and shapes',
		lesson: 3,
		proto: 'BOOL Rectangle(HDC hdc, int nLeft, int nTop, int nRight, int nBottom);',
		desc: 'Outlines a rectangle with the current pen and fills it with the current brush. Right and bottom are excluded. Select <code>NULL_BRUSH</code> for an outline only.',
	},
	{
		name: 'FillRect',
		group: 'Lines and shapes',
		lesson: 3,
		proto: 'int FillRect(HDC hdc, const RECT FAR* lprc, HBRUSH hbr);',
		desc: 'Fills a rectangle with a brush, without an outline. The brush is passed directly, so nothing needs to be selected.',
	},
	{
		name: 'SetRect',
		group: 'Lines and shapes',
		lesson: 3,
		proto: 'void SetRect(RECT FAR* lprc, int nLeft, int nTop, int nRight, int nBottom);',
		desc: 'Fills the four fields of a <code>RECT</code>. An aggregate initializer <code>RECT rc = { l, t, r, b };</code> does the same for a new variable.',
	},

	// GDI objects
	{
		name: 'GetStockObject',
		group: 'GDI objects',
		lesson: 1,
		proto: 'HGDIOBJ GetStockObject(int fnObject);',
		desc: 'Gets a predefined object: <code>BLACK_PEN</code>, <code>WHITE_PEN</code>, <code>NULL_PEN</code>, <code>BLACK_BRUSH</code>, <code>WHITE_BRUSH</code>, <code>NULL_BRUSH</code>, <code>SYSTEM_FONT</code> and others. Stock objects are never deleted. Cast the result to the type you need, for example <code>(HBRUSH)</code>.',
	},
	{
		name: 'SelectObject',
		group: 'GDI objects',
		lesson: 1,
		proto: 'HGDIOBJ SelectObject(HDC hdc, HGDIOBJ hgdiobj);',
		desc: 'Makes a pen, brush, font or bitmap the current one of its kind in the device context. Returns the object of the same kind that was selected before. Keep it and select it again when you are done.',
	},
	{
		name: 'DeleteObject',
		group: 'GDI objects',
		lesson: 3,
		proto: 'BOOL DeleteObject(HGDIOBJ hgdiobj);',
		desc: 'Deletes a pen, brush, font or bitmap that you created or loaded. Never delete an object that is still selected into a device context, and never a stock object.',
	},
	{
		name: 'CreateSolidBrush',
		group: 'GDI objects',
		lesson: 3,
		proto: 'HBRUSH CreateSolidBrush(COLORREF clrref);',
		desc: 'Creates a brush of one colour. On a display that cannot show the colour, the brush is dithered.',
	},
	{
		name: 'CreatePen',
		group: 'GDI objects',
		lesson: 3,
		proto: 'HPEN CreatePen(int fnPenStyle, int nWidth, COLORREF clrref);',
		desc: 'Creates a pen. Styles include <code>PS_SOLID</code>, <code>PS_DASH</code>, <code>PS_DOT</code> and <code>PS_NULL</code>. Dashed and dotted styles work only with a width of 1.',
	},
	{
		name: 'GetObject',
		group: 'GDI objects',
		lesson: 3,
		proto: 'int GetObject(HGDIOBJ hgdiobj, int cbBuffer, void FAR* lpvObject);',
		desc: 'Copies the description of a GDI object into a structure that matches its kind: <code>BITMAP</code> for a bitmap, <code>LOGFONT</code> for a font, <code>LOGPEN</code> for a pen, <code>LOGBRUSH</code> for a brush. Returns the number of bytes copied, or 0 on failure.',
	},

	// Text and fonts
	{
		name: 'TextOut',
		group: 'Text and fonts',
		lesson: 1,
		proto: 'BOOL TextOut(HDC hdc, int nXStart, int nYStart, LPCSTR lpszString, int cbString);',
		desc: 'Writes a string with the current font, text colour, background mode and text alignment. The string needs no terminating zero, because its length is passed.',
	},
	{
		name: 'DrawText',
		group: 'Text and fonts',
		lesson: 1,
		proto: 'int DrawText(HDC hdc, LPCSTR lpsz, int cb, RECT FAR* lprc, UINT fuFormat);',
		desc: 'Writes text formatted into a rectangle, for example centred with <code>DT_CENTER | DT_VCENTER | DT_SINGLELINE</code>. A length of -1 means "up to the terminating zero".',
	},
	{
		name: 'GetTextMetrics',
		group: 'Text and fonts',
		lesson: 1,
		proto: 'BOOL GetTextMetrics(HDC hdc, TEXTMETRIC FAR* lptm);',
		desc: 'Gets the measurements of the current font, for example <code>tmHeight</code> and <code>tmExternalLeading</code> for the line spacing.',
	},
	{
		name: 'SetTextColor',
		group: 'Text and fonts',
		lesson: 3,
		proto: 'COLORREF SetTextColor(HDC hdc, COLORREF clrref);',
		desc: 'Sets the colour of the letters. Returns the previous colour. Text gets the nearest colour the display can show, it is never dithered.',
	},
	{
		name: 'SetBkMode',
		group: 'Text and fonts',
		lesson: 3,
		proto: 'int SetBkMode(HDC hdc, int fnBkMode);',
		desc: '<code>OPAQUE</code>, the default, fills the background of text with the background colour. <code>TRANSPARENT</code> leaves it alone. Also applies to the gaps of dashed pens. Returns the previous mode.',
	},
	{
		name: 'SetTextAlign',
		group: 'Text and fonts',
		lesson: 3,
		proto: 'UINT SetTextAlign(HDC hdc, UINT fuAlign);',
		desc: 'Sets which point of the text lies at the position passed to <code>TextOut</code>. Combine one of <code>TA_LEFT</code>, <code>TA_CENTER</code>, <code>TA_RIGHT</code> with one of <code>TA_TOP</code>, <code>TA_BASELINE</code>, <code>TA_BOTTOM</code>. Returns the previous alignment.',
	},
	{
		name: 'CreateFont',
		group: 'Text and fonts',
		lesson: 3,
		proto: `HFONT CreateFont(int nHeight, int nWidth,
                 int nEscapement, int nOrientation, int fnWeight,
                 BYTE fbItalic, BYTE fbUnderline, BYTE fbStrikeOut,
                 BYTE fbCharSet, BYTE fbOutputPrecision,
                 BYTE fbClipPrecision, BYTE fbQuality,
                 BYTE fbPitchAndFamily, LPCSTR lpszFace);`,
		desc: 'Creates a logical font: a description of the font you want. When you select it, the <em>font mapper</em> picks the closest font that is installed. Delete it with <code>DeleteObject</code>.',
		params: [
			{ name: 'nHeight', text: 'Negative: the height of the characters in pixels. Positive: the height of the character cell, including internal leading. 0: a default size.' },
			{ name: 'nWidth', text: 'Average character width. 0: matching the height.' },
			{ name: 'nEscapement, nOrientation', text: 'Angle of the text line and of each character, in tenths of a degree. 0 for horizontal text.' },
			{ name: 'fnWeight', text: '0 to 1000. <code>FW_DONTCARE</code> (0), <code>FW_NORMAL</code> (400), <code>FW_BOLD</code> (700).' },
			{ name: 'fbItalic, fbUnderline, fbStrikeOut', text: '<code>TRUE</code> or <code>FALSE</code>.' },
			{ name: 'fbCharSet', text: '<code>ANSI_CHARSET</code> for Windows text, <code>OEM_CHARSET</code> for the MS-DOS character set, <code>SYMBOL_CHARSET</code> for fonts such as Symbol.' },
			{ name: 'fbOutputPrecision', text: 'How closely the result must match. <code>OUT_DEFAULT_PRECIS</code>, or <code>OUT_TT_PRECIS</code> to prefer a TrueType font when there are several with the same name.' },
			{ name: 'fbClipPrecision', text: 'How characters are clipped at the edge of the clipping region. <code>CLIP_DEFAULT_PRECIS</code>.' },
			{ name: 'fbQuality', text: '<code>DEFAULT_QUALITY</code>, <code>DRAFT_QUALITY</code> (bitmap fonts may be scaled), or <code>PROOF_QUALITY</code> (bitmap fonts are never scaled). Matters for bitmap fonts only.' },
			{ name: 'fbPitchAndFamily', text: 'Two values combined with <code>|</code>. The low bits are the pitch: <code>DEFAULT_PITCH</code>, <code>FIXED_PITCH</code> or <code>VARIABLE_PITCH</code>. The high bits are the family: <code>FF_DONTCARE</code>, <code>FF_ROMAN</code> (serif), <code>FF_SWISS</code> (sans serif), <code>FF_MODERN</code> (fixed width), <code>FF_SCRIPT</code> or <code>FF_DECORATIVE</code>. The font mapper uses them when no font has the requested face name.' },
			{ name: 'lpszFace', text: 'The face name, for example <code>"Arial"</code>, at most 31 characters. <code>NULL</code>: let the font mapper choose by the other values.' },
		],
	},
	{
		name: 'CreateFontIndirect',
		group: 'Text and fonts',
		lesson: 3,
		proto: 'HFONT CreateFontIndirect(const LOGFONT FAR* lplf);',
		desc: 'Like <code>CreateFont</code>, but takes a <code>LOGFONT</code> structure whose fields are the fourteen parameters. Fields that are 0 mean "default", so you can clear the structure and set only what matters.',
	},

	// Bitmaps
	{
		name: 'CreateCompatibleDC',
		group: 'Bitmaps',
		lesson: 3,
		proto: 'HDC CreateCompatibleDC(HDC hdc);',
		desc: 'Creates a memory device context with the same pixel format as <code>hdc</code>. Its drawing surface is the bitmap selected into it, at first a 1 × 1 monochrome bitmap. Delete it with <code>DeleteDC</code>.',
	},
	{
		name: 'DeleteDC',
		group: 'Bitmaps',
		lesson: 3,
		proto: 'BOOL DeleteDC(HDC hdc);',
		desc: 'Deletes a device context made with <code>CreateCompatibleDC</code>. Never use it for one from <code>GetDC</code> or <code>BeginPaint</code>.',
	},
	{
		name: 'BitBlt',
		group: 'Bitmaps',
		lesson: 3,
		proto: `BOOL BitBlt(HDC hdcDest, int nXDest, int nYDest,
            int nWidth, int nHeight,
            HDC hdcSrc, int nXSrc, int nYSrc, DWORD dwRop);`,
		desc: 'Copies a rectangle of pixels from one device context to another. Both are device contexts, never bitmaps.',
		params: [
			{ name: 'hdcDest, nXDest, nYDest', text: 'Where the pixels go: the destination device context and the top left corner there.' },
			{ name: 'nWidth, nHeight', text: 'The size of the rectangle, the same at source and destination.' },
			{ name: 'hdcSrc, nXSrc, nYSrc', text: 'Where the pixels come from. For a whole bitmap, (0, 0) in the memory device context it is selected into.' },
			{ name: 'dwRop', text: 'The raster operation: how source and destination combine. <code>SRCCOPY</code> copies, <code>SRCINVERT</code> combines with XOR, <code>SRCAND</code> with AND.' },
		],
	},

	// Resources
	{
		name: 'LoadIcon',
		group: 'Resources',
		lesson: 1,
		proto: 'HICON LoadIcon(HINSTANCE hinst, LPCSTR lpszIcon);',
		desc: 'Loads an icon resource of the program. With <code>NULL</code> as <code>hinst</code>, loads a predefined icon such as <code>IDI_APPLICATION</code>. Use <code>MAKEINTRESOURCE</code> for a numeric identifier. Icons are not deleted.',
	},
	{
		name: 'LoadCursor',
		group: 'Resources',
		lesson: 1,
		proto: 'HCURSOR LoadCursor(HINSTANCE hinst, LPCSTR lpszCursor);',
		desc: 'Loads a cursor resource, or a predefined cursor such as <code>IDC_ARROW</code> with <code>NULL</code> as <code>hinst</code>.',
	},
	{
		name: 'LoadBitmap',
		group: 'Resources',
		lesson: 3,
		proto: 'HBITMAP LoadBitmap(HINSTANCE hinst, LPCSTR lpszBitmap);',
		desc: 'Loads a bitmap resource and converts it to a GDI bitmap in the format of the display. Returns <code>NULL</code> if it is not found. Delete the bitmap with <code>DeleteObject</code>.',
	},
	{
		name: 'MAKEINTRESOURCE',
		group: 'Resources',
		lesson: 3,
		proto: '#define MAKEINTRESOURCE(i)  ((LPCSTR)MAKELP(0, (i)))',
		desc: 'A macro, not a function. Turns a resource number into a far pointer whose selector is 0, so that <code>Load...</code> functions can tell a number from a string name.',
	},

	// Memory
	{
		name: 'LocalAlloc',
		group: 'Memory',
		lesson: 2,
		proto: 'HLOCAL LocalAlloc(UINT fuAllocFlags, UINT fuAlloc);',
		desc: 'Allocates a block in the local heap, inside DGROUP. <code>LMEM_FIXED</code> returns a near pointer as the handle. <code>LMEM_MOVEABLE</code> returns a handle that must be locked.',
	},
	{
		name: 'LocalLock',
		group: 'Memory',
		lesson: 2,
		proto: 'void NEAR* LocalLock(HLOCAL hloc);',
		desc: 'Locks a moveable local block and returns its near address.',
	},
	{
		name: 'LocalUnlock',
		group: 'Memory',
		lesson: 2,
		proto: 'BOOL LocalUnlock(HLOCAL hloc);',
		desc: 'Unlocks a local block, so that it may move again.',
	},
	{
		name: 'LocalFree',
		group: 'Memory',
		lesson: 2,
		proto: 'HLOCAL LocalFree(HLOCAL hloc);',
		desc: 'Frees a local block. Returns <code>NULL</code> on success.',
	},
	{
		name: 'GlobalAlloc',
		group: 'Memory',
		lesson: 2,
		proto: 'HGLOBAL GlobalAlloc(UINT fuAlloc, DWORD cbAlloc);',
		desc: 'Allocates a block in the global heap, a segment of its own. Usually <code>GMEM_MOVEABLE</code>.',
	},
	{
		name: 'GlobalLock',
		group: 'Memory',
		lesson: 2,
		proto: 'void FAR* GlobalLock(HGLOBAL hglb);',
		desc: 'Locks a global block and returns a far pointer to it.',
	},
	{
		name: 'GlobalUnlock',
		group: 'Memory',
		lesson: 2,
		proto: 'BOOL GlobalUnlock(HGLOBAL hglb);',
		desc: 'Unlocks a global block.',
	},
	{
		name: 'GlobalFree',
		group: 'Memory',
		lesson: 2,
		proto: 'HGLOBAL GlobalFree(HGLOBAL hglb);',
		desc: 'Frees a global block. Returns <code>NULL</code> on success.',
	},

	// Strings and other helpers
	{
		name: 'MessageBox',
		group: 'Strings and other helpers',
		lesson: 1,
		proto: 'int MessageBox(HWND hwndParent, LPCSTR lpszText, LPCSTR lpszTitle, UINT fuStyle);',
		desc: 'Shows a modal message box and returns the button that was pressed, for example <code>IDOK</code>. Combine buttons such as <code>MB_OK</code> or <code>MB_YESNO</code> with an icon such as <code>MB_ICONINFORMATION</code>.',
	},
	{
		name: 'wsprintf',
		group: 'Strings and other helpers',
		lesson: 1,
		proto: 'int _cdecl wsprintf(LPSTR lpszOutput, LPCSTR lpszFormat, ...);',
		desc: 'Formats into a buffer like <code>sprintf</code>, but lives in Windows instead of the C library. Not <code>WINAPI</code>, because of the variable arguments. Strings for <code>%s</code> must be far pointers: cast them with <code>(LPSTR)</code>. No floating point.',
	},
	{
		name: 'lstrlen',
		group: 'Strings and other helpers',
		lesson: 3,
		proto: 'int lstrlen(LPCSTR lpszString);',
		desc: 'The length of a string, like <code>strlen</code>, but with a far pointer in every memory model. Windows also has <code>lstrcpy</code>, <code>lstrcat</code> and <code>lstrcmp</code>.',
	},
	{
		name: 'GetModuleFileName',
		group: 'Strings and other helpers',
		lesson: 11,
		proto: 'int GetModuleFileName(HINSTANCE hinst, LPSTR lpszFilename, int cbFileName);',
		desc: 'Writes the full path of the file a program was started from into a buffer, for example <code>C:\\LEARN\\TETRIS11\\TETRIS.EXE</code>. In MFC, the instance handle is <code>CWinApp::m_hInstance</code>.',
		params: [
			{ name: 'cbFileName', text: 'The size of the buffer. <code>_MAX_PATH</code> characters are enough.' },
			{ name: 'Return value', text: 'The length of the path, or 0 if it failed.' },
		],
	},
	{
		name: 'GetTickCount',
		group: 'Strings and other helpers',
		lesson: 1,
		proto: 'DWORD GetTickCount(void);',
		desc: 'Milliseconds since Windows started. On Windows 3.1, it advances in steps of about 55 ms, the period of the PC timer.',
	},
];

export const mfcGroups = [
	'The application',
	'Windows',
	'Dialogs',
	'Message maps',
	'Control bars',
	'Documents and views',
	'Device contexts',
	'GDI objects',
	'Objects, strings and collections',
	'Files and exceptions',
	'Helper classes',
];

const mfc: ApiEntry[] = [
	// The application
	{
		name: 'CWinApp',
		group: 'The application',
		lesson: 4,
		proto: `class CWinApp : public CCmdTarget
{
public:
    CWinApp(const char* pszAppName = NULL);

    HINSTANCE m_hInstance;      // as passed to WinMain
    int       m_nCmdShow;       // as passed to WinMain
    CWnd*     m_pMainWnd;       // the main window

    HICON   LoadIcon(UINT nIDResource) const;
    HCURSOR LoadStandardCursor(LPCSTR lpszCursorName) const;

    virtual BOOL InitInstance();
    virtual int  Run();
    virtual int  ExitInstance();
    ...
};`,
		desc: 'The base class of the application. A program has exactly one object of a class derived from it, usually a global variable called <code>theApp</code>. MFC\'s <code>WinMain</code> calls <code>InitInstance</code>, and then <code>Run</code>, which is the message loop.',
		params: [
			{ name: 'InitInstance', text: 'Override it to create the main window. Return <code>TRUE</code> to continue, or <code>FALSE</code> to end the program at once.' },
			{ name: 'm_pMainWnd', text: 'Set it to the main window in <code>InitInstance</code>. When this window is destroyed, MFC ends the message loop. If it is <code>NULL</code>, <code>Run</code> ends the program right away.' },
			{ name: 'LoadIcon', text: 'Loads an icon from the program\'s resources, by number.' },
			{ name: 'LoadStandardCursor', text: 'Loads a predefined cursor, such as <code>IDC_ARROW</code>.' },
		],
	},
	{
		name: 'CWinApp::ExitInstance',
		group: 'The application',
		lesson: 11,
		proto: 'virtual int ExitInstance();',
		desc: 'Called once at the end of the program, after the message loop. The main window is gone by then. Override it to free what the application object owns, and end with <code>return CWinApp::ExitInstance();</code>, which gives the exit code of the program. It is not called if <code>InitInstance</code> returned <code>FALSE</code>.',
	},
	{
		name: 'CWinApp: settings in an .INI file',
		group: 'The application',
		lesson: 12,
		proto: `UINT GetProfileInt(LPCSTR lpszSection, LPCSTR lpszEntry, int nDefault);
BOOL WriteProfileInt(LPCSTR lpszSection, LPCSTR lpszEntry, int nValue);
CString GetProfileString(LPCSTR lpszSection, LPCSTR lpszEntry,
                         LPCSTR lpszDefault = NULL);
BOOL WriteProfileString(LPCSTR lpszSection, LPCSTR lpszEntry,
                        LPCSTR lpszValue);`,
		desc: 'Read and write the entries of the program\'s <code>.INI</code> file. The file has the name of the program and is in the Windows directory. Its name is in <code>m_pszProfileName</code>, which MFC sets before <code>InitInstance</code>.',
		params: [
			{ name: 'lpszSection', text: 'The name in brackets, without the brackets.' },
			{ name: 'nDefault, lpszDefault', text: 'The result if the file or the entry does not exist.' },
			{ name: 'lpszValue', text: 'The new text. <code>NULL</code> deletes the entry.' },
			{ name: 'Return value', text: 'The <code>Write</code> functions return <code>FALSE</code> if the file cannot be written.' },
		],
	},
	{
		name: 'AfxGetApp',
		group: 'The application',
		lesson: 4,
		proto: 'CWinApp* AfxGetApp();',
		desc: 'Returns the application object, from anywhere in the program. The <code>CWinApp</code> constructor stores <code>this</code> in a global variable for it.',
	},
	{
		name: 'AfxMessageBox',
		group: 'The application',
		lesson: 6,
		proto: `int AfxMessageBox(LPCSTR lpszText, UINT nType = MB_OK,
                  UINT nIDHelp = 0);
int AfxMessageBox(UINT nIDPrompt, UINT nType = MB_OK,
                  UINT nIDHelp = (UINT)-1);`,
		desc: 'Shows a message box from anywhere in the program, also from objects without a window, such as the application or a document. The owner is the main window, and the caption is the application\'s name, the string <code>AFX_IDS_APP_TITLE</code>. The second form takes the text from the string table. Returns the button that was pressed, as <code>MessageBox</code> does.',
		params: [
			{ name: 'nType', text: 'Buttons and icon, as for <code>MessageBox</code>, for example <code>MB_OK | MB_ICONINFORMATION</code>.' },
			{ name: 'nIDHelp', text: 'A help context for F1. Leave the default.' },
		],
	},

	// Windows
	{
		name: 'CWnd',
		group: 'Windows',
		lesson: 4,
		proto: `class CWnd : public CCmdTarget
{
public:
    HWND m_hWnd;                // the window, or NULL

    BOOL    ShowWindow(int nCmdShow);
    void    UpdateWindow();
    LRESULT SendMessage(UINT message, WPARAM wParam = 0, LPARAM lParam = 0);
    int     MessageBox(LPCSTR lpszText, LPCSTR lpszCaption = NULL,
                       UINT nType = MB_OK);
    virtual BOOL DestroyWindow();
    ...
protected:
    virtual void PostNcDestroy();
};`,
		desc: 'The base class of all windows. A <code>CWnd</code> object holds the window handle in <code>m_hWnd</code>. Most member functions are the API functions of the same name, with the <code>HWND</code> parameter left out. <code>MessageBox</code> without a caption uses the application\'s name.',
		params: [
			{ name: 'PostNcDestroy', text: 'Called after the last message to the window, <code>WM_NCDESTROY</code>. <code>CFrameWnd</code> overrides it with <code>delete this</code>.' },
		],
	},
	{
		name: 'CFrameWnd::Create',
		group: 'Windows',
		lesson: 4,
		proto: `BOOL Create(LPCSTR lpszClassName,
            LPCSTR lpszWindowName,
            DWORD dwStyle = WS_OVERLAPPEDWINDOW,
            const RECT& rect = rectDefault,
            CWnd* pParentWnd = NULL,
            LPCSTR lpszMenuName = NULL,
            DWORD dwExStyle = 0,
            CCreateContext* pContext = NULL);`,
		desc: 'Creates the window for a <code>CFrameWnd</code> object, loads its menu, and stores the handle in <code>m_hWnd</code>. Returns <code>FALSE</code> on failure.',
		params: [
			{ name: 'lpszClassName', text: 'A registered window class, for example from <code>AfxRegisterWndClass</code>. <code>NULL</code>: MFC\'s own frame class, with a white background and MFC\'s icon.' },
			{ name: 'lpszWindowName', text: 'The title.' },
			{ name: 'dwStyle', text: 'The window style, as for <code>CreateWindow</code>.' },
			{ name: 'rect', text: '<code>left</code> and <code>top</code> are the position, <code>right - left</code> and <code>bottom - top</code> the size of the whole window. <code>rectDefault</code> lets Windows choose both.' },
			{ name: 'pParentWnd', text: '<code>NULL</code> for a main window.' },
			{ name: 'lpszMenuName', text: 'The menu resource, for example <code>MAKEINTRESOURCE(IDR_MAINMENU)</code>.' },
			{ name: 'dwExStyle, pContext', text: 'An extended style, and the document and view to create (Lesson 5). Leave the defaults.' },
		],
	},
	{
		name: 'AfxRegisterWndClass',
		group: 'Windows',
		lesson: 4,
		proto: `const char* AfxRegisterWndClass(UINT nClassStyle,
                                HCURSOR hCursor = 0,
                                HBRUSH hbrBackground = 0,
                                HICON hIcon = 0);`,
		desc: 'Registers a window class with MFC\'s window procedure and the given class style, cursor, background brush and icon, unless such a class exists already. Returns its name, which MFC makes up from the four values. The name is in a static buffer: use it before the next call, or copy it.',
	},
	{
		name: 'CFrameWnd::m_bAutoMenuEnable',
		group: 'Windows',
		lesson: 4,
		proto: 'BOOL m_bAutoMenuEnable;      // TRUE by default',
		desc: 'When <code>TRUE</code>, the frame window enables every menu item that has a handler, and disables every item without one, each time a menu opens. The <code>GRAYED</code> flag in the resource script no longer matters. When <code>FALSE</code>, menu items keep the state they have.',
	},

	// Control bars
	{
		name: 'CFrameWnd: OnCreate and RecalcLayout',
		group: 'Control bars',
		lesson: 12,
		proto: `afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);   // ON_WM_CREATE()
virtual void RecalcLayout();`,
		desc: 'Windows sends <code>WM_CREATE</code> while it creates the window. <code>CFrameWnd::OnCreate</code> creates the view. Call it first, and then create the bars. <code>RecalcLayout</code> gives each bar its strip and the view the rest of the client area. MFC calls it when the size of the frame changes.',
		params: [
			{ name: 'lpCreateStruct', text: 'The arguments of <code>CreateWindow</code>, as in <code>PreCreateWindow</code>.' },
			{ name: 'Return value', text: '0 to go on, -1 to cancel the creation of the window.' },
		],
	},
	{
		name: 'CStatusBar',
		group: 'Control bars',
		lesson: 12,
		proto: `class CStatusBar : public CControlBar
{
public:
    CStatusBar();
    BOOL Create(CWnd* pParentWnd,
                DWORD dwStyle = WS_CHILD | WS_VISIBLE | CBRS_BOTTOM,
                UINT nID = AFX_IDW_STATUS_BAR);
    BOOL SetIndicators(const UINT FAR* lpIDArray, int nIDCount);

    int  CommandToIndex(UINT nIDFind) const;
    BOOL SetPaneText(int nIndex, LPCSTR lpszNewText, BOOL bUpdate = TRUE);
    void SetPaneInfo(int nIndex, UINT nID, UINT nStyle, int cxWidth);
    ...
};`,
		desc: 'The bar at the bottom of a frame window. MFC calls its fields <em>panes</em> or <em>indicators</em>.',
		params: [
			{ name: 'SetIndicators', text: 'Sets the fields, from left to right. Each identifier needs a string of the same name, except <code>ID_SEPARATOR</code>. Call it after <code>Create</code>.' },
			{ name: 'nIDCount', text: 'The number of fields, not of bytes: <code>sizeof(array) / sizeof(UINT)</code>.' },
			{ name: 'SetPaneText', text: 'Writes into a field directly. An update handler is usually simpler.' },
			{ name: 'SetPaneInfo', text: 'Changes the identifier, the style (such as <code>SBPS_NORMAL</code>) and the width in pixels.' },
		],
	},
	{
		name: 'CToolBar',
		group: 'Control bars',
		lesson: 12,
		proto: `class CToolBar : public CControlBar
{
public:
    CToolBar();
    BOOL Create(CWnd* pParentWnd,
                DWORD dwStyle = WS_CHILD | WS_VISIBLE | CBRS_TOP,
                UINT nID = AFX_IDW_TOOLBAR);
    BOOL LoadBitmap(UINT nIDResource);
    BOOL SetButtons(const UINT FAR* lpIDArray, int nIDCount);

    void SetSizes(SIZE sizeButton, SIZE sizeImage);
    void SetButtonInfo(int nIndex, UINT nID, UINT nStyle, int iImage);
    ...
};`,
		desc: 'The bar at the top of a frame window. A button sends the <code>WM_COMMAND</code> of its identifier to the frame.',
		params: [
			{ name: 'LoadBitmap', text: 'Loads all pictures as one bitmap with 16 colours. Black, dark gray, light gray and white become the button colours of Windows.' },
			{ name: 'SetButtons', text: 'Connects the pictures with commands, in their order. <code>ID_SEPARATOR</code> makes a gap, and uses no picture.' },
			{ name: 'SetSizes', text: 'For other sizes than 24 by 22 pixels for a button and 16 by 15 for a picture. Call it before the bar is shown.' },
			{ name: 'SetButtonInfo', text: 'Changes one button, or the width of a gap.' },
		],
	},
	{
		name: 'CWnd::Invalidate',
		group: 'Windows',
		lesson: 6,
		proto: `void Invalidate(BOOL bErase = TRUE);
void InvalidateRect(LPCRECT lpRect, BOOL bErase = TRUE);`,
		desc: 'Adds the whole client area, or one rectangle of it, to the window\'s update region. Nothing is drawn yet: when the message queue is empty, Windows sends <code>WM_PAINT</code>, and the window draws everything at once. With <code>bErase</code>, <code>BeginPaint</code> first fills the region with the background brush of the window class.',
	},
	{
		name: 'CWnd::SetTimer',
		group: 'Windows',
		lesson: 8,
		proto: `UINT SetTimer(UINT nIDEvent, UINT nElapse,
              void (CALLBACK EXPORT* lpfnTimer)(HWND, UINT, UINT, DWORD));
BOOL KillTimer(int nIDEvent);

ON_WM_TIMER()       // calls  afx_msg void OnTimer(UINT nIDEvent);`,
		desc: 'Starts a timer that sends <code>WM_TIMER</code> to the window every <code>nElapse</code> milliseconds, until <code>KillTimer</code> or until the window is destroyed. Calling it again with the same identifier replaces the timer. The PC\'s clock ticks 18.2 times a second, so intervals are in effect multiples of about 55 ms. <code>WM_TIMER</code> comes only when the queue is empty, and a late timer sends one message, not several. Windows 3.1 has a limited number of timers for all programs together: <code>SetTimer</code> returns 0 when none is left.',
		params: [
			{ name: 'nIDEvent', text: 'A number of your choice, not 0, which <code>OnTimer</code> receives, so that one window can have several timers.' },
			{ name: 'nElapse', text: 'The interval in milliseconds.' },
			{ name: 'lpfnTimer', text: 'A function to call instead of sending <code>WM_TIMER</code>. Pass <code>NULL</code>: MFC 2.0 has no default for it.' },
		],
	},
	{
		name: 'CWnd::OnKeyDown',
		group: 'Windows',
		lesson: 8,
		proto: `ON_WM_KEYDOWN()
// calls  afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);`,
		desc: 'Handles <code>WM_KEYDOWN</code>, which Windows sends to the window with the keyboard focus when a key is pressed, and again while it is held down. Keys that are accelerators become commands instead and never arrive here. For typed characters, with shift state and keyboard layout applied, handle <code>WM_CHAR</code> with <code>OnChar</code>.',
		params: [
			{ name: 'nChar', text: 'The virtual-key code: <code>VK_LEFT</code>, <code>VK_RIGHT</code>, <code>VK_UP</code>, <code>VK_DOWN</code>, <code>VK_SPACE</code>, <code>VK_ESCAPE</code> and so on. Letters and digits use their upper-case ASCII codes, such as <code>\'P\'</code>.' },
			{ name: 'nRepCnt', text: 'How many key presses this message stands for. While a key is held, Windows repeats it, and adds repeats up if the program is slow.' },
			{ name: 'nFlags', text: 'Scan code and other details. Rarely needed.' },
		],
	},
	{
		name: 'CWnd::OnActivateApp',
		group: 'Windows',
		lesson: 8,
		proto: `ON_WM_ACTIVATEAPP()
// calls  afx_msg void OnActivateApp(BOOL bActive, HTASK hTask);`,
		desc: 'Handles <code>WM_ACTIVATEAPP</code>, which the top-level windows of a program get when the player switches to it (<code>bActive</code> is <code>TRUE</code>) or away from it (<code>FALSE</code>). <code>hTask</code> is the other program. In an SDI program, the frame window gets it, not the view.',
	},
	{
		name: 'CWnd::OnKillFocus',
		group: 'Windows',
		lesson: 8,
		proto: `ON_WM_KILLFOCUS()    // calls  afx_msg void OnKillFocus(CWnd* pNewWnd);
ON_WM_SETFOCUS()     // calls  afx_msg void OnSetFocus(CWnd* pOldWnd);`,
		desc: 'Handles <code>WM_KILLFOCUS</code>, which a window gets just before it loses the keyboard focus, and <code>WM_SETFOCUS</code>, just after it gets it. The focus goes elsewhere when the player switches to another program, minimizes this one, or opens a dialog or message box. Call the base class first.',
		params: [
			{ name: 'pNewWnd', text: 'The window that gets the focus, or <code>NULL</code>. It may be a temporary object, and may belong to another program: do not keep the pointer.' },
		],
	},

	{
		name: 'CWinApp::PreTranslateMessage',
		group: 'The application',
		lesson: 9,
		proto: `virtual BOOL PreTranslateMessage(MSG* pMsg);`,
		desc: '<code>CWinApp::Run</code> calls it for every message it takes from the queue, before <code>TranslateMessage</code> and <code>DispatchMessage</code>. The default lets the target window and its parents translate the message, with their own <code>PreTranslateMessage</code>: that is where a frame translates accelerators and a modeless dialog calls <code>IsDialogMessage</code>. Return <code>TRUE</code> to swallow the message; otherwise call the base class.',
		params: [
			{ name: 'pMsg', text: 'The message as <code>GetMessage</code> returned it: <code>hwnd</code>, <code>message</code>, <code>wParam</code>, <code>lParam</code>, <code>time</code>, <code>pt</code>. You may change it.' },
		],
	},

	// Dialogs
	{
		name: 'CWnd::GetDlgItem',
		group: 'Dialogs',
		lesson: 9,
		proto: `CWnd* GetDlgItem(int nID) const;`,
		desc: 'Finds the child window with the identifier <code>nID</code>: in a dialog, the control from the template. The pointer is to a temporary <code>CWnd</code>, unless MFC already knows the window: use it at once, and do not keep it, because MFC deletes temporary objects at idle time. It returns <code>NULL</code> if there is no such control.',
		params: [
			{ name: 'nID', text: 'The identifier of the control, such as <code>IDOK</code> or <code>IDC_PICTURE</code>.' },
		],
	},
	{
		name: 'CWnd::ShowWindow',
		group: 'Dialogs',
		lesson: 9,
		proto: `BOOL ShowWindow(int nCmdShow);
BOOL IsWindowVisible() const;
BOOL EnableWindow(BOOL bEnable = TRUE);
CWnd* SetActiveWindow();`,
		desc: 'Shows or hides any window, a control as much as a main window. A hidden control is still there, with its position and size, but it neither paints nor takes input. <code>EnableWindow(FALSE)</code> keeps a control visible but grey, without input. <code>SetActiveWindow</code> makes a top-level window of the program the active one, and returns the one that was active before.',
		params: [
			{ name: 'nCmdShow', text: '<code>SW_HIDE</code> hides. <code>SW_SHOW</code> shows and activates a top-level window. <code>SW_SHOWNOACTIVATE</code> shows it without activating it, so the keyboard focus stays where it was. Others: <code>SW_SHOWNORMAL</code>, <code>SW_MINIMIZE</code>, <code>SW_MAXIMIZE</code>.' },
			{ name: 'Return value', text: 'Whether the window was visible before the call.' },
		],
	},
	{
		name: 'CWnd: position and size',
		group: 'Dialogs',
		lesson: 9,
		proto: `void GetWindowRect(LPRECT lpRect) const;      // screen coordinates
void GetClientRect(LPRECT lpRect) const;      // client: left, top = 0, 0

void ClientToScreen(LPPOINT lpPoint) const;
void ClientToScreen(LPRECT lpRect) const;
void ScreenToClient(LPPOINT lpPoint) const;
void ScreenToClient(LPRECT lpRect) const;

void MoveWindow(int x, int y, int nWidth, int nHeight, BOOL bRepaint = TRUE);
void MoveWindow(LPCRECT lpRect, BOOL bRepaint = TRUE);
BOOL SetWindowPos(const CWnd* pWndInsertAfter, int x, int y,
                  int cx, int cy, UINT nFlags);
void CenterWindow(CWnd* pAlternateOwner = NULL);`,
		desc: '<code>GetWindowRect</code> gives the whole window with its border and caption, in screen coordinates. <code>GetClientRect</code> gives the inside, in the window\'s own client coordinates, so its top left is always (0, 0). The conversions belong to the window whose client area is meant. <code>MoveWindow</code> and <code>SetWindowPos</code> take the position of a child window in its parent\'s client coordinates, and of a top-level window, such as a dialog, in screen coordinates. A <code>CRect</code> or <code>CPoint</code> can be passed where <code>LPRECT</code> or <code>LPPOINT</code> is asked.',
		params: [
			{ name: 'pWndInsertAfter', text: 'The window to put this one behind, or <code>&amp;wndTop</code>, <code>&amp;wndBottom</code>. Ignored with <code>SWP_NOZORDER</code>; then <code>NULL</code> is fine.' },
			{ name: 'nFlags', text: '<code>SWP_NOZORDER</code> keeps the order of the windows; <code>SWP_NOACTIVATE</code> does not activate the window; <code>SWP_NOMOVE</code> and <code>SWP_NOSIZE</code> ignore the position or the size; <code>SWP_SHOWWINDOW</code> and <code>SWP_HIDEWINDOW</code> show or hide it.' },
			{ name: 'CenterWindow', text: 'Centres a dialog or other popup over its owner, or over <code>pAlternateOwner</code>, but always inside the screen. It calls <code>SetWindowPos</code> without <code>SWP_NOACTIVATE</code>, so it activates the window.' },
		],
	},
	{
		name: 'CDialog',
		group: 'Dialogs',
		lesson: 9,
		proto: `class CDialog : public CWnd
{
public:
    // modal: construct with the template, then DoModal
    CDialog(UINT nIDTemplate, CWnd* pParentWnd = NULL);
    virtual int DoModal();
    void EndDialog(int nResult);

    virtual BOOL OnInitDialog();
protected:
    virtual void OnOK();
    virtual void OnCancel();
    virtual void DoDataExchange(CDataExchange* pDX);    // from CWnd

    // modeless: see CDialog::Create
    CDialog();
    BOOL Create(UINT nIDTemplate, CWnd* pParentWnd = NULL);
};`,
		desc: 'A dialog built from a template. ClassWizard derives a class for each dialog, with the template\'s identifier as <code>IDD</code>. <code>DoModal</code> runs the dialog modally and returns the value passed to <code>EndDialog</code>: <code>IDOK</code>, <code>IDCANCEL</code>, or <code>-1</code> if the dialog could not be created. Buttons with the identifiers <code>IDOK</code> and <code>IDCANCEL</code>, and the keys <kbd>Enter</kbd> and <kbd>Esc</kbd>, call <code>OnOK</code> and <code>OnCancel</code>.',
		params: [
			{ name: 'pParentWnd', text: 'The owner, which is disabled while a modal dialog is open. <code>NULL</code>: the main window.' },
			{ name: 'OnOK', text: 'Calls <code>UpdateData(TRUE)</code>, and <code>EndDialog(IDOK)</code> only if that succeeded.' },
			{ name: 'OnCancel', text: 'Calls <code>EndDialog(IDCANCEL)</code>, without data exchange.' },
		],
	},
	{
		name: 'CDialog::OnInitDialog',
		group: 'Dialogs',
		lesson: 9,
		proto: `virtual BOOL OnInitDialog();     // ClassWizard: WM_INITDIALOG`,
		desc: 'Called for <code>WM_INITDIALOG</code>, after the controls exist and before the dialog appears. Call the base class first: it calls <code>UpdateData(FALSE)</code>, which fills the controls from the members. Then set up what DDX cannot do, such as the items of a list box or the text of a static control.',
		params: [
			{ name: 'Return value', text: '<code>TRUE</code>: Windows puts the focus on the first control that takes it. <code>FALSE</code>: you have set the focus yourself, or want it left alone.' },
		],
	},
	{
		name: 'CDialog::Create',
		group: 'Dialogs',
		lesson: 9,
		proto: `protected:
    BOOL Create(UINT nIDTemplate, CWnd* pParentWnd = NULL);

// and in CWnd
    virtual BOOL DestroyWindow();
    virtual void PostNcDestroy();`,
		desc: 'Creates a modeless dialog and returns at once. It is protected, so only a class derived from <code>CDialog</code> can call it. Make the object with <code>new</code>. Without <code>WS_VISIBLE</code> in the template, the dialog stays hidden until <code>ShowWindow</code>. End it with <code>DestroyWindow</code>, not <code>EndDialog</code>, which would only hide it. Override <code>PostNcDestroy</code> with <code>delete this</code>.',
		params: [
			{ name: 'pParentWnd', text: 'The owner. The dialog stays above it, and is destroyed with it. <code>NULL</code>: the main window.' },
			{ name: 'Return value', text: '<code>FALSE</code> if the dialog could not be created. MFC has then called <code>PostNcDestroy</code> already. If that deletes the object, do not delete it again.' },
		],
	},
	{
		name: 'CWnd::SetDlgItemText',
		group: 'Dialogs',
		lesson: 10,
		proto: `void SetDlgItemText(int nID, LPCSTR lpszString);
int  GetDlgItemText(int nID, LPSTR lpStr, int nMaxCount) const;`,
		desc: 'Sets or reads the text of a control in a dialog. Short for <code>SetWindowText</code> and <code>GetWindowText</code> on the control that <code>GetDlgItem(nID)</code> finds.',
		params: [
			{ name: 'nID', text: 'The identifier of the control.' },
			{ name: 'nMaxCount', text: 'The size of the buffer <code>lpStr</code>. A longer text is cut off. The terminating zero is always written.' },
			{ name: 'Return value', text: 'The number of characters copied, without the terminating zero.' },
		],
	},
	{
		name: 'DDX_Text, DDX_Check, DDV_MinMaxInt',
		group: 'Dialogs',
		lesson: 10,
		proto: `void AFXAPI DDX_Text(CDataExchange* pDX, int nIDC, int& value);
void AFXAPI DDX_Text(CDataExchange* pDX, int nIDC, long& value);
void AFXAPI DDX_Text(CDataExchange* pDX, int nIDC, CString& value);
void AFXAPI DDX_Check(CDataExchange* pDX, int nIDC, int& value);
void AFXAPI DDX_Control(CDataExchange* pDX, int nIDC, CWnd& rControl);

void AFXAPI DDV_MinMaxInt(CDataExchange* pDX, int value, int minVal, int maxVal);
void AFXAPI DDV_MaxChars(CDataExchange* pDX, CString const& value, int nChars);

// in CWnd
BOOL UpdateData(BOOL bSaveAndValidate = TRUE);
virtual void DoDataExchange(CDataExchange* pDX);`,
		desc: 'Dialog data exchange and validation. ClassWizard writes the calls into <code>DoDataExchange</code>, between the <code>AFX_DATA_MAP</code> markers. <code>UpdateData</code> creates a <code>CDataExchange</code> and calls <code>DoDataExchange</code>. A DDV line must follow the DDX line of the same control.',
		params: [
			{ name: 'pDX', text: 'Its member <code>m_bSaveAndValidate</code> says the direction: <code>FALSE</code> from the members to the controls, <code>TRUE</code> back, with the checks. <code>pDX->Fail()</code> ends the exchange with an error.' },
			{ name: 'nIDC', text: 'The identifier of the control.' },
			{ name: 'DDX_Check', text: 'For a check box: 0 unchecked, 1 checked, 2 indeterminate.' },
			{ name: 'DDX_Control', text: 'Attaches a control object to the control, the first time, to call its member functions. ClassWizard calls it a <strong>Control</strong> variable.' },
			{ name: 'DDV_MaxChars', text: 'Checks the length only, when the data goes to the members. To limit what can be typed, call <code>CEdit::LimitText</code>.' },
		],
	},
	{
		name: 'CColorDialog',
		group: 'Dialogs',
		lesson: 10,
		proto: `class CColorDialog : public CDialog
{
public:
    CColorDialog(COLORREF clrInit = 0, DWORD dwFlags = 0,
                 CWnd* pParentWnd = NULL);
    virtual int DoModal();
    COLORREF GetColor() const;

    CHOOSECOLOR m_cc;           // the structure for ChooseColor
};`,
		desc: 'The common dialog for colours, from <code>COMMDLG.DLL</code>. Construct it, call <code>DoModal</code>, and after <code>IDOK</code> take the colour with <code>GetColor</code>. The other common dialogs work the same way: <code>CFileDialog</code>, <code>CFontDialog</code>, <code>CPrintDialog</code>, and the modeless <code>CFindReplaceDialog</code>.',
		params: [
			{ name: 'clrInit', text: 'The colour selected at the start. The constructor sets <code>CC_RGBINIT</code> itself, unless the colour is black (0).' },
			{ name: 'dwFlags', text: '<code>CC_RGBINIT</code> starts with <code>clrInit</code> (Windows 3.1 does not show black as selected, even with this flag); <code>CC_FULLOPEN</code> shows the part for custom colours at once; <code>CC_PREVENTFULLOPEN</code> hides it.' },
		],
	},
	{
		name: 'CWnd::OnCtlColor',
		group: 'Dialogs',
		lesson: 10,
		proto: `ON_WM_CTLCOLOR()
// calls  afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);`,
		desc: 'Handles <code>WM_CTLCOLOR</code>, which a control sends to its parent before it paints. Return the brush for the control\'s background; you may also set the text and background colours in <code>pDC</code>. The brush must live longer than the call: keep it as a member. <code>CDialog::OnCtlColor</code> returns the grey of <code>SetDialogBkColor</code>, but not for edit fields and list boxes, which stay white; call it for the controls you do not handle.',
		params: [
			{ name: 'pDC', text: 'The device context the control paints with.' },
			{ name: 'pWnd', text: 'The control. <code>GetDlgCtrlID</code> tells which one. A temporary object: do not keep the pointer.' },
			{ name: 'nCtlColor', text: '<code>CTLCOLOR_BTN</code>, <code>CTLCOLOR_DLG</code>, <code>CTLCOLOR_EDIT</code>, <code>CTLCOLOR_LISTBOX</code>, <code>CTLCOLOR_MSGBOX</code>, <code>CTLCOLOR_SCROLLBAR</code> or <code>CTLCOLOR_STATIC</code>.' },
		],
	},
	{
		name: 'CListBox',
		group: 'Dialogs',
		lesson: 10,
		proto: `class CListBox : public CWnd
{
public:
    int  AddString(LPCSTR lpszItem);
    int  InsertString(int nIndex, LPCSTR lpszItem);
    int  DeleteString(UINT nIndex);
    void ResetContent();
    int  GetCount() const;

    int  GetCurSel() const;
    int  SetCurSel(int nSelect);
    BOOL SetTabStops(int nTabStops, LPINT rgTabStops);
};`,
		desc: 'A list box control. In a dialog, attach it to a member with <code>DDX_Control</code>, and fill it in <code>OnInitDialog</code>. With <code>LBS_SORT</code>, <code>AddString</code> inserts in alphabetical order; without it, at the end. <code>AddString</code> returns the index of the new item, or <code>LB_ERR</code>.',
		params: [
			{ name: 'SetCurSel', text: 'Selects an item in a list box with single selection. <code>-1</code> removes the selection.' },
			{ name: 'SetTabStops', text: 'Tab stops in dialog units, for a list box with <code>LBS_USETABSTOPS</code>.' },
		],
	},

	// Message maps
	{
		name: 'BEGIN_MESSAGE_MAP',
		group: 'Message maps',
		lesson: 4,
		proto: `// In the class declaration (.H), as its last line:
    DECLARE_MESSAGE_MAP()

// In the implementation (.CPP):
BEGIN_MESSAGE_MAP(CMyClass, CBaseClass)
    // one entry per handled message
END_MESSAGE_MAP()`,
		desc: 'A message map is a table of the messages a class handles, with a pointer to the table of its base class. <code>DECLARE_MESSAGE_MAP</code> declares the table and a virtual function that returns it. <code>BEGIN_MESSAGE_MAP</code> and <code>END_MESSAGE_MAP</code> define them. The base class must be the direct base class, or messages that it handles get lost.',
	},
	{
		name: 'ON_WM_PAINT',
		group: 'Message maps',
		lesson: 4,
		proto: `ON_WM_PAINT()       // calls  afx_msg void OnPaint();`,
		desc: 'One entry for <code>WM_PAINT</code>. Every <code>ON_WM_...</code> macro fixes the name and the parameters of its handler, which MFC unpacks from <code>wParam</code> and <code>lParam</code>. For example, <code>ON_WM_CREATE()</code> calls <code>int OnCreate(LPCREATESTRUCT)</code>. <code>afx_msg</code> is an empty macro that marks handlers for the reader.',
	},
	{
		name: 'ON_COMMAND',
		group: 'Message maps',
		lesson: 4,
		proto: `ON_COMMAND(id, memberFxn)   // calls  afx_msg void memberFxn();`,
		desc: 'One entry for <code>WM_COMMAND</code> with a menu item or control identifier. You choose the name of the handler. The macro casts the member function pointer, so the compiler does not notice a handler with the wrong parameters.',
	},
	{
		name: 'ON_UPDATE_COMMAND_UI',
		group: 'Message maps',
		lesson: 6,
		proto: `ON_UPDATE_COMMAND_UI(id, memberFxn)
                    // calls  afx_msg void memberFxn(CCmdUI* pCmdUI);`,
		desc: 'One entry for the state of a command: called just before a menu with the item opens. The handler decides with the <code>CCmdUI</code> object whether the item is enabled, checked, or has another text. Commands and their update handlers travel the same route, so the class that handles a command usually handles its update too.',
	},
	{
		name: 'CCmdUI',
		group: 'Message maps',
		lesson: 6,
		proto: `class CCmdUI
{
public:
    UINT m_nID;                 // the command

    virtual void Enable(BOOL bOn = TRUE);
    virtual void SetCheck(int nCheck = 1);  // 0, 1 or 2
    virtual void SetRadio(BOOL bOn = TRUE);
    virtual void SetText(LPCSTR lpszText);
    ...
};`,
		desc: 'Stands for one menu item, toolbar button or field of the status bar in an update handler. MFC creates one for each item when a menu opens, and for the bars when the program is idle, and routes it like a command.',
		params: [
			{ name: 'Enable', text: 'Enables or grays the item. If the handler does not call it and <code>m_bAutoMenuEnable</code> is set, MFC enables the item only if some object has a command handler for it.' },
			{ name: 'SetCheck', text: 'Sets (1) or removes (0) the check mark.' },
			{ name: 'SetRadio', text: 'Like <code>SetCheck</code>, but with a dot, for one choice of several.' },
			{ name: 'SetText', text: 'Replaces the whole caption, including the accelerator text after <code>\\t</code>. A toolbar button ignores it.' },
		],
	},
	{
		name: 'CCmdTarget::OnCmdMsg',
		group: 'Message maps',
		lesson: 6,
		proto: `virtual BOOL OnCmdMsg(UINT nID, int nCode, void* pExtra,
                      AFX_CMDHANDLERINFO* pHandlerInfo);`,
		desc: 'Looks for a command in the object\'s message map and its base classes\' maps, calls the handler, and returns <code>TRUE</code> if it found one. <code>CFrameWnd</code>, <code>CView</code> and <code>CDocument</code> override it to pass the command on: the frame asks the active view, itself and the application; the view asks itself and its document; the document asks itself and its template. Override it to add objects to the route.',
		params: [
			{ name: 'nCode', text: '<code>CN_COMMAND</code> (0) for a command, <code>CN_UPDATE_COMMAND_UI</code> (-1) for an update.' },
		],
	},

	// Device contexts
	{
		name: 'CPaintDC',
		group: 'Device contexts',
		lesson: 4,
		proto: `class CPaintDC : public CDC
{
public:
    CPaintDC(CWnd* pWnd);       // calls BeginPaint
    virtual ~CPaintDC();        // calls EndPaint
    PAINTSTRUCT m_ps;
};`,
		desc: 'The device context for <code>OnPaint</code>. Create it as a local variable: the constructor calls <code>BeginPaint</code>, and the destructor calls <code>EndPaint</code> when the handler returns.',
	},
	{
		name: 'CDC: lines and shapes',
		group: 'Device contexts',
		lesson: 4,
		proto: `class CDC : public CObject
{
public:
    HDC m_hDC;

    virtual CGdiObject* SelectStockObject(int nIndex);
    CPen*   SelectObject(CPen* pPen);
    CBrush* SelectObject(CBrush* pBrush);

    void   FillRect(LPCRECT lpRect, CBrush* pBrush);
    BOOL   Rectangle(int x1, int y1, int x2, int y2);
    BOOL   Rectangle(LPCRECT lpRect);
    CPoint MoveTo(int x, int y);
    BOOL   LineTo(int x, int y);
    ...
};`,
		desc: 'A device context. Every GDI function that takes an <code>HDC</code> is a member function of the same name, with the <code>HDC</code> left out. <code>SelectObject</code> returns the object that was selected before, as a pointer. If MFC has no object for that handle, it makes a <em>temporary</em> one, which it deletes when the program is idle again, so do not keep the pointer after the handler returns. <code>SelectStockObject</code> returns a <code>CGdiObject*</code>: cast it to the kind you selected.',
	},
	{
		name: 'CDC: bitmaps',
		group: 'Device contexts',
		lesson: 4,
		proto: `CDC();                          // no device context yet
virtual ~CDC();                 // deletes it, if there is one
BOOL     CreateCompatibleDC(CDC* pDC);
CBitmap* SelectObject(CBitmap* pBitmap);
BOOL     BitBlt(int x, int y, int nWidth, int nHeight,
                CDC* pSrcDC, int xSrc, int ySrc, DWORD dwRop);`,
		desc: 'A memory device context is a local <code>CDC</code> on which you call <code>CreateCompatibleDC</code>. Its destructor calls <code>DeleteDC</code>. The pattern from Lesson 3 stays the same, including selecting the old bitmap back.',
	},
	{
		name: 'CDC: text',
		group: 'Device contexts',
		lesson: 4,
		proto: `virtual CFont*   SelectObject(CFont* pFont);
virtual COLORREF SetTextColor(COLORREF crColor);
int              SetBkMode(int nBkMode);
UINT             SetTextAlign(UINT nFlags);
virtual BOOL     TextOut(int x, int y, LPCSTR lpszString, int nCount);
BOOL             TextOut(int x, int y, const CString& str);`,
		desc: 'The text functions of Lesson 3, as members of <code>CDC</code>.',
	},
	{
		name: 'CDC::ExtTextOut',
		group: 'Device contexts',
		lesson: 8,
		proto: `virtual BOOL ExtTextOut(int x, int y, UINT nOptions, LPCRECT lpRect,
                        LPCSTR lpszString, UINT nCount, LPINT lpDxWidths);
virtual COLORREF SetBkColor(COLORREF crColor);`,
		desc: '<code>TextOut</code> with a rectangle. With <code>ETO_OPAQUE</code>, it first fills the rectangle with the background colour, set with <code>SetBkColor</code>, so the new text replaces the old one completely, even if it is shorter. With 256 colours and no palette, the background colour becomes the nearest solid colour: it cannot be dithered.',
		params: [
			{ name: 'nOptions', text: '<code>ETO_OPAQUE</code> fills <code>lpRect</code> first; <code>ETO_CLIPPED</code> clips the text to it. Both may be combined, or 0.' },
			{ name: 'lpRect', text: 'The rectangle, in logical coordinates. May be <code>NULL</code> if <code>nOptions</code> is 0.' },
			{ name: 'lpDxWidths', text: 'The distance from each character to the next, or <code>NULL</code> for the font\'s own spacing.' },
		],
	},
	{
		name: 'CDC: clipping',
		group: 'Device contexts',
		lesson: 7,
		proto: `virtual int  GetClipBox(LPRECT lpRect) const;
virtual BOOL RectVisible(LPCRECT lpRect) const;`,
		desc: 'In <code>OnDraw</code>, the DC draws only inside the update region: everything else is clipped. <code>GetClipBox</code> returns the smallest rectangle around that region, in logical coordinates. <code>RectVisible</code> tells whether any part of a rectangle lies inside it, so that you can skip what would be clipped anyway.',
	},
	{
		name: 'CDC: coordinates',
		group: 'Device contexts',
		lesson: 7,
		proto: `virtual int    SetMapMode(int nMapMode);
virtual CPoint SetViewportOrg(int x, int y);
        CPoint SetWindowOrg(int x, int y);
virtual CSize  SetViewportExt(int cx, int cy);
virtual CSize  SetWindowExt(int cx, int cy);
void LPtoDP(LPRECT lpRect) const;
void DPtoLP(LPRECT lpRect) const;`,
		desc: 'GDI functions take logical coordinates. The DC maps them to device coordinates, the pixels of the window: <code>xDevice = (xLogical - xWindowOrg) * xViewportExt / xWindowExt + xViewportOrg</code>, and the same for y. In <code>MM_TEXT</code>, the default, one logical unit is one pixel and only the origins can be moved.',
		params: [
			{ name: 'nMapMode', text: '<code>MM_TEXT</code> (pixels, y down); <code>MM_LOMETRIC</code>, <code>MM_HIMETRIC</code>, <code>MM_LOENGLISH</code>, <code>MM_HIENGLISH</code>, <code>MM_TWIPS</code> (0.1 mm, 0.01 mm, 0.01 inch, 0.001 inch, 1/1440 inch, y up); <code>MM_ISOTROPIC</code> and <code>MM_ANISOTROPIC</code> (units set with the extents, the same in x and y or not).' },
			{ name: 'SetViewportOrg', text: 'The device point where the window origin appears. Returns the old origin.' },
			{ name: 'SetWindowExt, SetViewportExt', text: 'The ratio of device units to logical units. Ignored except in <code>MM_ISOTROPIC</code> and <code>MM_ANISOTROPIC</code>. Set the window extent first.' },
			{ name: 'LPtoDP, DPtoLP', text: 'Convert between the two, for example a rectangle for <code>InvalidateRect</code>, which takes device coordinates.' },
		],
	},
	{
		name: 'CDC::PatBlt',
		group: 'Device contexts',
		lesson: 7,
		proto: `BOOL PatBlt(int x, int y, int nWidth, int nHeight, DWORD dwRop);`,
		desc: 'Fills a rectangle without a source bitmap: with the selected brush (<code>PATCOPY</code>), or with black or white (<code>BLACKNESS</code>, <code>WHITENESS</code>).',
	},

	// GDI objects
	{
		name: 'CGdiObject',
		group: 'GDI objects',
		lesson: 4,
		proto: `class CGdiObject : public CObject
{
public:
    HGDIOBJ m_hObject;          // the GDI object, or NULL
    HGDIOBJ GetSafeHandle() const;
    BOOL DeleteObject();
    int  GetObject(int nCount, LPVOID lpObject) const;
    virtual ~CGdiObject();      // calls DeleteObject
};`,
		desc: 'The base class of <code>CPen</code>, <code>CBrush</code>, <code>CFont</code> and <code>CBitmap</code>. Constructing one creates no GDI object yet. A <code>Create...</code> or <code>Load...</code> member does that. The destructor deletes the GDI object. It must not be selected into a device context at that moment. <code>GetSafeHandle</code> returns the handle, for functions that want one: cast it to <code>HBRUSH</code>, <code>HPEN</code> and so on. It returns <code>NULL</code> even if it is called with a <code>NULL</code> pointer.',
	},
	{
		name: 'CBrush',
		group: 'GDI objects',
		lesson: 4,
		proto: `CBrush();
CBrush(COLORREF crColor);       // a solid brush
BOOL CreateSolidBrush(COLORREF crColor);`,
		desc: 'A brush. An array of brushes uses the constructor without parameters, so create them with <code>CreateSolidBrush</code>.',
	},
	{
		name: 'CBitmap',
		group: 'GDI objects',
		lesson: 4,
		proto: `BOOL LoadBitmap(UINT nIDResource);
BOOL LoadBitmap(LPCSTR lpszResourceName);`,
		desc: 'A bitmap, loaded from the program\'s resources by number or name. No <code>MAKEINTRESOURCE</code> is needed for a number.',
	},
	{
		name: 'CBitmap::CreateCompatibleBitmap',
		group: 'GDI objects',
		lesson: 7,
		proto: `BOOL CreateCompatibleBitmap(CDC* pDC, int nWidth, int nHeight);`,
		desc: 'Creates an empty bitmap with the colour format of the device of <code>pDC</code>, to draw into through a memory DC. Pass the DC of the screen: a new memory DC holds a monochrome bitmap of one pixel, and a bitmap compatible with it would be monochrome too. The contents are undefined until you draw.',
	},
	{
		name: 'CFont',
		group: 'GDI objects',
		lesson: 4,
		proto: `BOOL CreateFont(int nHeight, int nWidth, int nEscapement,
                int nOrientation, int nWeight, BYTE bItalic,
                BYTE bUnderline, BYTE cStrikeOut, BYTE nCharSet,
                BYTE nOutPrecision, BYTE nClipPrecision,
                BYTE nQuality, BYTE nPitchAndFamily,
                LPCSTR lpszFacename);
BOOL CreateFontIndirect(const LOGFONT FAR* lpLogFont);`,
		desc: 'A font. The parameters are those of the Windows function <a href="/learn-msvc/reference/api/#api-createfont"><code>CreateFont</code></a>.',
	},

	// Documents and views
	{
		name: 'CSingleDocTemplate',
		group: 'Documents and views',
		lesson: 5,
		proto: `CSingleDocTemplate(UINT nIDResource,
                   CRuntimeClass* pDocClass,
                   CRuntimeClass* pFrameClass,
                   CRuntimeClass* pViewClass);`,
		desc: 'Ties a document class, a frame window class and a view class together, for a program that has one document at a time. <code>CWinApp::AddDocTemplate</code> registers it. When the user chooses <strong>File New</strong>, the template creates the three objects, or, after the first time, reuses them.',
		params: [
			{ name: 'nIDResource', text: 'The identifier of the frame\'s menu, icon, keyboard accelerators and document string. AppWizard calls it <code>IDR_MAINFRAME</code>.' },
			{ name: 'pDocClass, pFrameClass, pViewClass', text: 'The three classes, as <code>RUNTIME_CLASS(CTetrisDoc)</code> and so on. Each must use <code>DECLARE_DYNCREATE</code>, so that the template can create objects of it.' },
		],
	},
	{
		name: 'DECLARE_DYNCREATE',
		group: 'Documents and views',
		lesson: 5,
		proto: `// In the class declaration (.H):
    DECLARE_DYNCREATE(CMyClass)

// In the implementation (.CPP):
IMPLEMENT_DYNCREATE(CMyClass, CBaseClass)

// Where an object must be created:
RUNTIME_CLASS(CMyClass)     // a CRuntimeClass*`,
		desc: 'Gives a class a <code>CRuntimeClass</code> object with its name, its base class and a function that creates an object of it. <code>RUNTIME_CLASS</code> returns a pointer to that object, and its <code>CreateObject</code> member creates an object without the caller knowing the class. The class needs a constructor without parameters, which may be protected.',
	},
	{
		name: 'CDocument',
		group: 'Documents and views',
		lesson: 5,
		proto: `class CDocument : public CCmdTarget
{
public:
    void SetModifiedFlag(BOOL bModified = TRUE);
    void UpdateAllViews(CView* pSender, LPARAM lHint = 0L,
                        CObject* pHint = NULL);

    virtual void DeleteContents();
    virtual BOOL OnNewDocument();
    ...
};`,
		desc: 'The base class of a document, which holds the data of the program. A program with one document reuses the same object for every <strong>File New</strong>.',
		params: [
			{ name: 'OnNewDocument', text: 'Called for every new document, also when the object is reused. Override it to initialize the data, and call the base class first. The base class calls <code>DeleteContents</code>. Return <code>FALSE</code> if something failed.' },
			{ name: 'UpdateAllViews', text: 'Calls <code>OnUpdate</code> of every view of the document, except <code>pSender</code>. Call it after you change the data.' },
			{ name: 'SetModifiedFlag', text: 'Marks the document as changed, so that MFC asks whether to save it before it is closed.' },
		],
	},
	{
		name: 'CView',
		group: 'Documents and views',
		lesson: 5,
		proto: `class CView : public CWnd
{
public:
    CDocument* GetDocument() const;
protected:
    virtual void OnInitialUpdate();
    virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);
    virtual void OnDraw(CDC* pDC) = 0;
    ...
};`,
		desc: 'The base class of a view: a child window in the frame\'s client area that shows a document. AppWizard gives your view a <code>GetDocument</code> that returns your document class, and checks the type in the Debug build.',
		params: [
			{ name: 'OnDraw', text: 'Draws the view. <code>CView::OnPaint</code> creates the <code>CPaintDC</code> and calls it, so a view handles no <code>WM_PAINT</code> itself. Take everything you draw from the document.' },
			{ name: 'OnUpdate', text: 'Called by <code>UpdateAllViews</code>. The default invalidates the whole view, so that <code>OnDraw</code> runs again.' },
			{ name: 'OnInitialUpdate', text: 'Called after the document is new or opened. The default calls <code>OnUpdate</code>.' },
		],
	},
	{
		name: 'CView::OnUpdate',
		group: 'Documents and views',
		lesson: 7,
		proto: `// in CDocument
void UpdateAllViews(CView* pSender, LPARAM lHint = 0L,
                    CObject* pHint = NULL);
// in CView
virtual void OnUpdate(CView* pSender, LPARAM lHint, CObject* pHint);`,
		desc: '<code>UpdateAllViews</code> calls <code>OnUpdate</code> of every view of the document, except <code>pSender</code>. The two hints pass on what has changed, in any form the document and its views agree on. The default <code>OnUpdate</code> ignores them and invalidates the whole view. <code>OnInitialUpdate</code> calls it with hint 0.',
		params: [
			{ name: 'pSender', text: 'The view that made the change and has already updated itself, or <code>NULL</code>.' },
			{ name: 'lHint', text: 'A number, for example which part has changed.' },
			{ name: 'pHint', text: 'An object with more detail, if a number is not enough.' },
		],
	},
	{
		name: 'CView::OnPrepareDC',
		group: 'Documents and views',
		lesson: 7,
		proto: `virtual void OnPrepareDC(CDC* pDC, CPrintInfo* pInfo = NULL);`,
		desc: '<code>CView::OnPaint</code> calls it after creating the <code>CPaintDC</code> and before <code>OnDraw</code>. Override it to set the mapping mode and origins in one place. Call it yourself on a <code>CClientDC</code> when you need the same coordinates outside <code>OnDraw</code>. For printing, MFC calls it too, with <code>pInfo</code>.',
	},
	{
		name: 'CView::OnInitialUpdate',
		group: 'Documents and views',
		lesson: 8,
		proto: `virtual void OnInitialUpdate();`,
		desc: 'Called once the view and its document are ready: after the view is created, and in an SDI program again after every <strong>New</strong>, after <code>OnNewDocument</code>. The default calls <code>OnUpdate(NULL, 0, NULL)</code>. Override it for what a view must do at the start of every document, and call the base class first.',
	},
	{
		name: 'CWnd::PreCreateWindow',
		group: 'Documents and views',
		lesson: 5,
		proto: `virtual BOOL PreCreateWindow(CREATESTRUCT& cs);

typedef struct tagCREATESTRUCT
{
    void FAR* lpCreateParams;
    HINSTANCE hInstance;
    HMENU     hMenu;
    HWND      hwndParent;
    int       cy, cx, y, x;
    LONG      style;
    LPCSTR    lpszName;
    LPCSTR    lpszClass;
    DWORD     dwExStyle;
} CREATESTRUCT;`,
		desc: 'Called by MFC just before it creates a window, with the parameters it is going to pass to <code>CreateWindowEx</code>. Override it to change them: the style, the size, the window class. Call the base class at the end, which fills in a class name if there is none. Return <code>FALSE</code> to cancel. It is how you change windows that MFC creates for you, such as the frame and the view of a document template.',
	},

	// Helper classes
	// Objects, strings and collections
	{
		name: 'CObject',
		group: 'Objects, strings and collections',
		lesson: 11,
		proto: `class CObject
{
public:
    virtual ~CObject();
    BOOL IsKindOf(const CRuntimeClass* pClass) const;
    BOOL IsSerializable() const;
    virtual void Serialize(CArchive& ar);
    ...
protected:
    CObject();
private:                        // cannot be copied
    CObject(const CObject& objectSrc);
    void operator=(const CObject& objectSrc);
};

DECLARE_SERIAL(class_name)                              // in the class
IMPLEMENT_SERIAL(class_name, base_class_name, wSchema)  // in the .CPP file
RUNTIME_CLASS(class_name)                               // its CRuntimeClass*`,
		desc: 'The base class of most MFC classes. A class with <code>DECLARE_SERIAL</code> can be read from an archive. It needs a constructor without parameters, which may be protected.',
		params: [
			{ name: 'IsKindOf', text: '<code>TRUE</code> if the object is of this class, or of a class derived from it.' },
			{ name: 'Serialize', text: 'Override it to write and read the members. Call the base class first.' },
			{ name: 'wSchema', text: 'The version of the class in a file. Increase it when you change what <code>Serialize</code> writes.' },
		],
	},
	{
		name: 'CString',
		group: 'Objects, strings and collections',
		lesson: 11,
		proto: `class CString
{
public:
    CString();
    CString(const CString& stringSrc);
    CString(const char* psz);

    int  GetLength() const;
    BOOL IsEmpty() const;
    void Empty();
    operator const char*() const;

    CString Left(int nCount) const;
    CString Mid(int nFirst) const;
    CString Mid(int nFirst, int nCount) const;
    CString Right(int nCount) const;
    int Find(char ch) const;
    int Find(const char* pszSub) const;
    int ReverseFind(char ch) const;

    int  CompareNoCase(const char* psz) const;
    void MakeUpper();
    void MakeLower();
    BOOL LoadString(UINT nID);
    ...                         // =, +, +=, ==, <, []
};`,
		desc: 'A string that manages its own memory. Every copy has its own text. It is not derived from <code>CObject</code>.',
		params: [
			{ name: 'operator const char*', text: 'Lets you pass a <code>CString</code> where a C string is expected. Do not change the text through this pointer. For <code>wsprintf</code>, cast to <code>LPCSTR</code>.' },
			{ name: 'Find, ReverseFind', text: 'The index of the first or last match, or <code>-1</code>.' },
			{ name: 'LoadString', text: 'Loads a string resource, up to 255 characters.' },
		],
	},
	{
		name: 'CObArray',
		group: 'Objects, strings and collections',
		lesson: 11,
		proto: `class CObArray : public CObject
{
public:
    CObArray();
    int  GetSize() const;
    void SetSize(int nNewSize, int nGrowBy = -1);

    CObject*  operator[](int nIndex) const;
    CObject*& operator[](int nIndex);

    int  Add(CObject* newElement);
    void InsertAt(int nIndex, CObject* newElement, int nCount = 1);
    void RemoveAt(int nIndex, int nCount = 1);
    void RemoveAll();

    void Serialize(CArchive& ar);
    ...
};`,
		desc: 'A growing array of pointers to objects. It never deletes the objects themselves. The other arrays, such as <code>CStringArray</code> and <code>CWordArray</code>, have the same functions for their type of element.',
		params: [
			{ name: 'Add', text: 'Appends an element, and returns its index.' },
			{ name: 'InsertAt', text: 'Inserts an element. The ones from this index on move up by one.' },
			{ name: 'RemoveAt', text: 'Takes the pointer out of the array, and closes the gap.' },
			{ name: 'Serialize', text: 'Writes the number of elements and all objects. When loading, it creates the objects with <code>new</code>.' },
		],
	},

	// Files and exceptions
	{
		name: 'CFile',
		group: 'Files and exceptions',
		lesson: 11,
		proto: `class CFile : public CObject
{
public:
    CFile();
    virtual BOOL Open(const char* pszFileName, UINT nOpenFlags,
                      CFileException* pError = NULL);
    virtual UINT Read(void FAR* lpBuf, UINT nCount);
    virtual void Write(const void FAR* lpBuf, UINT nCount);
    virtual void Close();
    virtual void Abort();

    static void PASCAL Rename(const char* pszOldName, const char* pszNewName);
    static void PASCAL Remove(const char* pszFileName);
    static BOOL PASCAL GetStatus(const char* pszFileName, CFileStatus& rStatus);
    ...
};`,
		desc: 'A file on a disk, without a buffer of its own. <code>Open</code> returns <code>FALSE</code> if it fails. The other functions throw a <code>CFileException</code>. The destructor closes the file.',
		params: [
			{ name: 'nOpenFlags', text: '<code>modeRead</code>, <code>modeWrite</code> or <code>modeReadWrite</code>. Add <code>modeCreate</code> to make or empty the file, and <code>shareDenyWrite</code> or <code>shareExclusive</code> to keep other programs away.' },
			{ name: 'pError', text: 'Gets the reason if <code>Open</code> fails. With <code>modeCreate</code>, always pass it: without it, MFC 2.0 goes on after a failed creation, and tries to delete the file.' },
			{ name: 'Abort', text: 'Closes the file and ignores all errors. For <code>CATCH</code>.' },
			{ name: 'GetStatus', text: '<code>FALSE</code> if there is no such file. Otherwise, it fills in the size, the dates and the attributes.' },
		],
	},
	{
		name: 'CArchive',
		group: 'Files and exceptions',
		lesson: 11,
		proto: `class CArchive
{
public:
    CArchive(CFile* pFile, UINT nMode, int nBufSize = 512,
             void FAR* lpBuf = NULL);
    BOOL IsLoading() const;
    BOOL IsStoring() const;
    void Close();

    CArchive& operator<<(BYTE by);      // also WORD, LONG, DWORD,
    CArchive& operator>>(BYTE& by);     // float and double
    ...
};

CArchive& operator<<(CArchive& ar, const CString& string);
CArchive& operator>>(CArchive& ar, CString& string);
CArchive& operator<<(CArchive& ar, const CObject* pOb);`,
		desc: 'Writes values and objects to a file, or reads them. Reading throws a <code>CArchiveException</code> if the file ends too early, or does not fit the program.',
		params: [
			{ name: 'nMode', text: '<code>CArchive::load</code> or <code>CArchive::store</code>. With <code>| CArchive::bNoFlushOnDelete</code>, the destructor does not touch the file.' },
			{ name: 'Close', text: 'Writes the rest of the buffer, and disconnects the archive from the file. Then close the file.' },
			{ name: 'operator>> for objects', text: '<code>DECLARE_SERIAL</code> adds one for a pointer to your class. It creates the object.' },
		],
	},
	{
		name: 'TRY, CATCH, END_CATCH',
		group: 'Files and exceptions',
		lesson: 11,
		proto: `TRY
{
}
CATCH(exception_class, e)       // exception_class* e
{
}
AND_CATCH(exception_class, e)   // any number of them
{
}
END_CATCH

CATCH_ALL(e)                    // CException* e, instead of CATCH
{
}
END_CATCH_ALL

THROW_LAST();                   // in CATCH: pass it on`,
		desc: 'MFC\'s exceptions, for a compiler without them. The destructors of local objects between the error and <code>TRY</code> do not run.',
		params: [
			{ name: 'CFileException', text: 'Its <code>m_cause</code> is, for example, <code>fileNotFound</code>, <code>accessDenied</code> or <code>diskFull</code>. Throw one yourself with <code>AfxThrowFileException(cause)</code>.' },
			{ name: 'CArchiveException', text: 'Its <code>m_cause</code> is, for example, <code>endOfFile</code>, <code>badClass</code>, <code>badIndex</code> or <code>badSchema</code>. Throw one yourself with <code>AfxThrowArchiveException(cause)</code>.' },
			{ name: 'CMemoryException', text: 'Thrown by <code>new</code>, which never returns <code>NULL</code> in an MFC program.' },
		],
	},

	{
		name: 'CPoint',
		group: 'Helper classes',
		lesson: 5,
		proto: `class CPoint : public tagPOINT     // int x, y;
{
public:
    CPoint();
    CPoint(int initX, int initY);
    ...
};`,
		desc: 'A <code>POINT</code> with constructors and operators. Its members <code>x</code> and <code>y</code> are public.',
	},
	{
		name: 'CRect',
		group: 'Helper classes',
		lesson: 4,
		proto: `class CRect : public tagRECT
{
public:
    CRect(int l, int t, int r, int b);
    int  Width() const;
    int  Height() const;
    void InflateRect(int x, int y);
    void OffsetRect(int x, int y);
    operator LPRECT();
    operator LPCRECT() const;
    ...
};`,
		desc: 'A <code>RECT</code> with member functions. Because of its conversion operators, you can pass a <code>CRect</code> wherever a function expects a pointer to a <code>RECT</code>. <code>InflateRect</code> with negative values shrinks the rectangle on all sides. <code>OffsetRect</code> moves it.',
	},
];

for (const e of mfc) e.lib = 'mfc';
api.push(...mfc);

export const byName = new Map(api.map((e) => [e.name, e]));

/** The anchor of an entry on its reference page. */
export function anchor(name: string): string {
	return 'api-' + name.toLowerCase().replace(/[^a-z0-9]+/g, '-').replace(/-$/, '');
}

/** The reference page of an entry. */
export function refPage(e: ApiEntry): string {
	return e.lib === 'mfc' ? '/learn-msvc/reference/mfc/' : '/learn-msvc/reference/api/';
}
