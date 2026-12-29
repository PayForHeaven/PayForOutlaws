#ifndef WIN_MINIMAL
#define WIN_MINIMAL
typedef unsigned char BYTE; typedef unsigned short WORD; typedef unsigned int DWORD; typedef int BOOL; typedef int LONG; typedef unsigned long long ULONG_PTR; typedef long long LONG_PTR; typedef ULONG_PTR WPARAM; typedef LONG_PTR LPARAM; typedef LONG_PTR LRESULT; typedef unsigned long long SIZE_T; typedef unsigned short WCHAR; typedef void *HANDLE; typedef HANDLE HWND; typedef HANDLE HINSTANCE; typedef HANDLE HDC; typedef HANDLE HBRUSH; typedef HANDLE HFONT; typedef HANDLE HICON; typedef HANDLE HKEY; typedef HANDLE HGLOBAL; typedef HANDLE HMENU; typedef HANDLE HGDIOBJ; typedef HANDLE HCURSOR; typedef HANDLE HPEN; typedef HANDLE HBITMAP;
typedef struct { LONG x,y; } POINT;
typedef struct { LONG left,top,right,bottom; } RECT;
typedef struct { HWND hwnd; DWORD message; WPARAM wParam; LPARAM lParam; DWORD time; POINT pt; DWORD lPrivate; } MSG;
typedef LRESULT (*WNDPROC)(HWND,DWORD,WPARAM,LPARAM);
typedef struct { DWORD cbSize,dwFlags; HWND hwndTrack; DWORD dwHoverTime; } TRACKMOUSEEVENT;
typedef struct { DWORD cbSize,style; WNDPROC lpfnWndProc; int cbClsExtra,cbWndExtra; HINSTANCE hInstance; HICON hIcon; HCURSOR hCursor; HBRUSH hbrBackground; const WCHAR *lpszMenuName,*lpszClassName; HICON hIconSm; } WNDCLASSEXW;
typedef struct { HDC hdc; BOOL fErase; RECT rcPaint; BOOL fRestore,fIncUpdate; BYTE rgbReserved[32]; } PAINTSTRUCT;
typedef struct { DWORD CtlType,CtlID,itemID,itemAction,itemState; HWND hwndItem; HDC hDC; RECT rcItem; ULONG_PTR itemData; } DRAWITEMSTRUCT;
typedef struct { HWND hwndOwner; void *pidlRoot; WCHAR *pszDisplayName; const WCHAR *lpszTitle; DWORD ulFlags; void *lpfn; LPARAM lParam; int iImage; } BROWSEINFOW;
typedef struct { DWORD dwLowDateTime,dwHighDateTime; } FILETIME;
typedef struct { DWORD cb; WCHAR *lpReserved,*lpDesktop,*lpTitle; DWORD dwX,dwY,dwXSize,dwYSize,dwXCountChars,dwYCountChars,dwFillAttribute,dwFlags; WORD wShowWindow,cbReserved2; BYTE *lpReserved2; HANDLE hStdInput,hStdOutput,hStdError; } STARTUPINFOW;
typedef struct { HANDLE hProcess,hThread; DWORD dwProcessId,dwThreadId; } PROCESS_INFORMATION;
typedef struct { DWORD GdiplusVersion; void* DebugEventCallback; BOOL SuppressBackgroundThread,SuppressExternalCodecs; } GDIPLUSSTARTUPINPUT;
typedef struct { DWORD biSize; LONG biWidth,biHeight; WORD biPlanes,biBitCount; DWORD biCompression,biSizeImage; LONG biXPelsPerMeter,biYPelsPerMeter; DWORD biClrUsed,biClrImportant; } BITMAPINFOHEADER;
typedef struct { BITMAPINFOHEADER bmiHeader; DWORD bmiColors[1]; } BITMAPINFO;
typedef struct { DWORD dwFileAttributes; FILETIME ftCreationTime,ftLastAccessTime,ftLastWriteTime; DWORD nFileSizeHigh,nFileSizeLow,dwReserved0,dwReserved1; WCHAR cFileName[260],cAlternateFileName[14]; } WIN32_FIND_DATAW;
typedef struct { DWORD dwSize,cntUsage,th32ProcessID; ULONG_PTR th32DefaultHeapID; DWORD th32ModuleID,cntThreads,th32ParentProcessID; LONG pcPriClassBase; DWORD dwFlags; WCHAR szExeFile[260]; } PROCESSENTRY32W;
typedef struct { unsigned int Data1; unsigned short Data2,Data3; unsigned char Data4[8]; } GUID;
#define API(ret,name,args) extern ret (*name) args
#define INVALID_HANDLE ((HANDLE)(LONG_PTR)-1)
#define HKCU ((HKEY)(LONG_PTR)(int)0x80000001)
#define HKLM ((HKEY)(LONG_PTR)(int)0x80000002)
#define WS_CHILD 0x40000000u
#define WS_VISIBLE 0x10000000u
#define WS_TABSTOP 0x00010000u
#define WS_BORDER 0x00800000u
#define WS_CAPTION 0x00c00000u
#define WS_SYSMENU 0x00080000u
#define WS_MINIMIZEBOX 0x00020000u
#define WS_CLIPCHILDREN 0x02000000u
#define WS_VSCROLL 0x00200000u
#define RGB(r,g,b) ((DWORD)((r)|((g)<<8)|((b)<<16)))
#define WM_CREATE 1
#define WM_DESTROY 2
#define WM_PAINT 15
#define WM_CLOSE 16
#define WM_COMMAND 0x111
#define WM_DRAWITEM 0x2b
#define WM_CTLCOLORSTATIC 0x138
#define WM_CTLCOLOREDIT 0x133
#define WM_CTLCOLORLISTBOX 0x134
#define WM_SETFONT 0x30
#define WM_SETICON 0x80
#define WM_SETFOCUS 7
#define WM_KEYDOWN 0x100
#define BM_SETSTYLE 0xf4
#define BM_GETCHECK 0xf0
#define BM_SETCHECK 0xf1
#define CB_ADDSTRING 0x143
#define CB_RESETCONTENT 0x14b
#define CB_GETCURSEL 0x147
#define CB_GETLBTEXT 0x148
#define CB_SETCURSEL 0x14e
#define CBN_SELCHANGE 1
#define EN_CHANGE 0x300
#define EM_SETLIMITTEXT 0xc5
#define MB_OK 0
#define MB_ICONWARNING 0x30
#define MB_ICONERROR 0x10
#define MB_ICONINFORMATION 0x40
#define MB_YESNO 4
#define IDYES 6
#define DT_LEFT 0
#define DT_CENTER 1
#define DT_VCENTER 4
#define DT_SINGLELINE 0x20
#define DT_WORDBREAK 0x10
#define DT_NOPREFIX 0x800
/* The project imports only Windows system libraries. */
API(void,ExitProcess,(DWORD));
API(HANDLE,CreateMutexW,(void*,BOOL,const WCHAR*));
API(WORD,GetUserDefaultUILanguage,(void));
API(HINSTANCE,GetModuleHandleW,(const WCHAR*));
API(DWORD,GetModuleFileNameW,(HINSTANCE,WCHAR*,DWORD));
API(WCHAR*,GetCommandLineW,(void));
API(DWORD,GetEnvironmentVariableW,(const WCHAR*,WCHAR*,DWORD));
API(DWORD,GetTempPathW,(DWORD,WCHAR*));
API(DWORD,GetCurrentProcessId,(void));
API(DWORD,GetTickCount,(void));
API(DWORD,GetLastError,(void));
API(void,SetLastError,(DWORD));
API(HANDLE,GetCurrentProcess,(void));
API(HANDLE,OpenProcess,(DWORD,BOOL,DWORD));
API(DWORD,GetWindowsDirectoryW,(WCHAR*,DWORD));
API(HWND,GetShellWindow,(void));
API(DWORD,GetWindowThreadProcessId,(HWND,DWORD*));
API(BOOL,OpenProcessToken,(HANDLE,DWORD,HANDLE*));
API(BOOL,GetTokenInformation,(HANDLE,DWORD,void*,DWORD,DWORD*));
API(BOOL,DuplicateTokenEx,(HANDLE,DWORD,void*,DWORD,DWORD,HANDLE*));
API(BOOL,CreateProcessWithTokenW,(HANDLE,DWORD,const WCHAR*,WCHAR*,DWORD,void*,const WCHAR*,STARTUPINFOW*,PROCESS_INFORMATION*));
API(BOOL,CreateEnvironmentBlock,(void**,HANDLE,BOOL));
API(BOOL,DestroyEnvironmentBlock,(void*));
API(BOOL,SetFileAttributesW,(const WCHAR*,DWORD));
API(DWORD,GetFileAttributesW,(const WCHAR*));
API(BOOL,CreateDirectoryW,(const WCHAR*,void*));
API(BOOL,RemoveDirectoryW,(const WCHAR*));
API(BOOL,DeleteFileW,(const WCHAR*));
API(BOOL,CopyFileW,(const WCHAR*,const WCHAR*,BOOL));
API(BOOL,MoveFileExW,(const WCHAR*,const WCHAR*,DWORD));
API(HANDLE,CreateFileW,(const WCHAR*,DWORD,DWORD,void*,DWORD,DWORD,HANDLE));
API(BOOL,ReadFile,(HANDLE,void*,DWORD,DWORD*,void*));
API(BOOL,WriteFile,(HANDLE,const void*,DWORD,DWORD*,void*));
API(BOOL,FlushFileBuffers,(HANDLE));
API(BOOL,CloseHandle,(HANDLE));
API(DWORD,GetFileSize,(HANDLE,DWORD*));
API(DWORD,GetPrivateProfileStringW,(const WCHAR*,const WCHAR*,const WCHAR*,WCHAR*,DWORD,const WCHAR*));
API(BOOL,WritePrivateProfileStringW,(const WCHAR*,const WCHAR*,const WCHAR*,const WCHAR*));
API(int,MultiByteToWideChar,(DWORD,DWORD,const char*,int,WCHAR*,int));
API(HANDLE,FindFirstFileW,(const WCHAR*,WIN32_FIND_DATAW*));
API(BOOL,FindNextFileW,(HANDLE,WIN32_FIND_DATAW*));
API(BOOL,FindClose,(HANDLE));
API(HANDLE,CreateToolhelp32Snapshot,(DWORD,DWORD));
API(BOOL,Process32FirstW,(HANDLE,PROCESSENTRY32W*));
API(BOOL,Process32NextW,(HANDLE,PROCESSENTRY32W*));
API(void,Sleep,(DWORD));
API(HGLOBAL,GlobalAlloc,(DWORD,SIZE_T));
API(void*,GlobalLock,(HGLOBAL));
API(BOOL,GlobalUnlock,(HGLOBAL));
API(HGLOBAL,GlobalFree,(HGLOBAL));
API(int,CompareStringOrdinal,(const WCHAR*,int,const WCHAR*,int,BOOL));
API(LONG,RegOpenKeyExW,(HKEY,const WCHAR*,DWORD,DWORD,HKEY*));
API(LONG,RegQueryValueExW,(HKEY,const WCHAR*,DWORD*,DWORD*,BYTE*,DWORD*));
API(LONG,RegCloseKey,(HKEY));
API(LONG,RegCreateKeyExW,(HKEY,const WCHAR*,DWORD,WCHAR*,DWORD,DWORD,void*,HKEY*,DWORD*));
API(LONG,RegSetValueExW,(HKEY,const WCHAR*,DWORD,DWORD,const BYTE*,DWORD));
API(LONG,RegDeleteTreeW,(HKEY,const WCHAR*));
API(LONG,BCryptGenRandom,(HANDLE,BYTE*,DWORD,DWORD));
API(WORD,RegisterClassExW,(const WNDCLASSEXW*));
API(HWND,CreateWindowExW,(DWORD,const WCHAR*,const WCHAR*,DWORD,int,int,int,int,HWND,HMENU,HINSTANCE,void*));
API(LRESULT,DefWindowProcW,(HWND,DWORD,WPARAM,LPARAM));
API(BOOL,ShowWindow,(HWND,int));
API(BOOL,SetWindowPos,(HWND,HWND,int,int,int,int,DWORD));
API(BOOL,UpdateWindow,(HWND));
API(BOOL,DestroyWindow,(HWND));
API(void,PostQuitMessage,(int));
API(BOOL,GetMessageW,(MSG*,HWND,DWORD,DWORD));
API(BOOL,TranslateMessage,(const MSG*));
API(LRESULT,DispatchMessageW,(const MSG*));
API(BOOL,IsDialogMessageW,(HWND,MSG*));
API(BOOL,SetWindowTextW,(HWND,const WCHAR*));
API(int,GetWindowTextW,(HWND,WCHAR*,int));
API(LRESULT,SendMessageW,(HWND,DWORD,WPARAM,LPARAM));
API(HWND,SetFocus,(HWND));
API(BOOL,EnableWindow,(HWND,BOOL));
API(BOOL,InvalidateRect,(HWND,const RECT*,BOOL));
API(HDC,BeginPaint,(HWND,PAINTSTRUCT*));
API(BOOL,EndPaint,(HWND,const PAINTSTRUCT*));
API(int,FillRect,(HDC,const RECT*,HBRUSH));
API(int,DrawTextW,(HDC,const WCHAR*,int,RECT*,DWORD));
API(BOOL,DrawFocusRect,(HDC,const RECT*));
API(BOOL,GetClientRect,(HWND,RECT*));
API(BOOL,GetWindowRect,(HWND,RECT*));
API(BOOL,ScreenToClient,(HWND,POINT*));
API(HWND,GetFocus,(void));
API(int,GetDlgCtrlID,(HWND));
API(LONG_PTR,SetWindowLongPtrW,(HWND,int,LONG_PTR));
API(LRESULT,CallWindowProcW,(WNDPROC,HWND,DWORD,WPARAM,LPARAM));
API(BOOL,TrackMouseEvent,(TRACKMOUSEEVENT*));
API(HCURSOR,SetCursor,(HCURSOR));
API(HMENU,CreatePopupMenu,(void));
API(BOOL,AppendMenuW,(HMENU,DWORD,ULONG_PTR,const WCHAR*));
API(int,TrackPopupMenu,(HMENU,DWORD,int,int,int,HWND,const RECT*));
API(BOOL,DestroyMenu,(HMENU));
API(BOOL,AdjustWindowRectEx,(RECT*,DWORD,BOOL,DWORD));
API(int,GetSystemMetrics,(int));
API(int,MessageBoxW,(HWND,const WCHAR*,const WCHAR*,DWORD));
API(HICON,LoadIconW,(HINSTANCE,const WCHAR*));
API(HANDLE,LoadImageW,(HINSTANCE,const WCHAR*,DWORD,int,int,DWORD));
API(HCURSOR,LoadCursorW,(HINSTANCE,const WCHAR*));
API(BOOL,DrawIconEx,(HDC,int,int,HICON,int,int,DWORD,HBRUSH,DWORD));
API(BOOL,OpenClipboard,(HWND));
API(BOOL,CloseClipboard,(void));
API(BOOL,EmptyClipboard,(void));
API(HANDLE,SetClipboardData,(DWORD,HANDLE));
API(BOOL,SetProcessDPIAware,(void));
API(HDC,GetDC,(HWND));
API(int,ReleaseDC,(HWND,HDC));
API(int,GetDeviceCaps,(HDC,int));
API(HBRUSH,CreateSolidBrush,(DWORD));
API(HDC,CreateCompatibleDC,(HDC));
API(HBITMAP,CreateCompatibleBitmap,(HDC,int,int));
API(BOOL,BitBlt,(HDC,int,int,int,int,HDC,int,int,DWORD));
API(BOOL,DeleteDC,(HDC));
API(HPEN,CreatePen,(int,int,DWORD));
API(BOOL,RoundRect,(HDC,int,int,int,int,int,int));
API(BOOL,MoveToEx,(HDC,int,int,POINT*));
API(BOOL,LineTo,(HDC,int,int));
API(BOOL,Ellipse,(HDC,int,int,int,int));
API(int,SaveDC,(HDC));
API(BOOL,RestoreDC,(HDC,int));
API(int,IntersectClipRect,(HDC,int,int,int,int));
API(HGDIOBJ,GetStockObject,(int));
API(int,SetStretchBltMode,(HDC,int));
API(int,StretchDIBits,(HDC,int,int,int,int,int,int,int,int,const void*,const BITMAPINFO*,DWORD,DWORD));
API(LONG,DwmSetWindowAttribute,(HWND,DWORD,const void*,DWORD));
API(HFONT,CreateFontW,(int,int,int,int,int,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,DWORD,const WCHAR*));
API(HGDIOBJ,SelectObject,(HDC,HGDIOBJ));
API(BOOL,DeleteObject,(HGDIOBJ));
API(DWORD,SetTextColor,(HDC,DWORD));
API(DWORD,SetBkColor,(HDC,DWORD));
API(int,SetBkMode,(HDC,int));
API(HINSTANCE,ShellExecuteW,(HWND,const WCHAR*,const WCHAR*,const WCHAR*,const WCHAR*,int));
API(void*,SHBrowseForFolderW,(BROWSEINFOW*));
API(BOOL,SHGetPathFromIDListW,(const void*,WCHAR*));
API(LONG,SHGetFolderPathW,(HWND,int,HANDLE,DWORD,WCHAR*));
API(LONG,CoInitializeEx,(void*,DWORD));
API(void,CoUninitialize,(void));
API(void,CoTaskMemFree,(void*));
API(LONG,CoCreateInstance,(const GUID*,void*,DWORD,const GUID*,void**));
API(int,GdiplusStartup,(ULONG_PTR*,const GDIPLUSSTARTUPINPUT*,void*));
API(void,GdiplusShutdown,(ULONG_PTR));
API(int,GdipCreateFromHDC,(HDC,void**));
API(int,GdipSetPageUnit,(void*,int));
API(int,GdipSetSmoothingMode,(void*,int));
API(int,GdipCreatePath,(int,void**));
API(int,GdipAddPathArc,(void*,float,float,float,float,float,float));
API(int,GdipClosePathFigure,(void*));
API(int,GdipCreateSolidFill,(DWORD,void**));
API(int,GdipFillPath,(void*,void*,void*));
API(int,GdipCreatePen1,(DWORD,float,int,void**));
API(int,GdipDrawPath,(void*,void*,void*));
API(int,GdipDeletePen,(void*));
API(int,GdipDeleteBrush,(void*));
API(int,GdipDeletePath,(void*));
API(int,GdipDeleteGraphics,(void*));
API(DWORD,WaitForSingleObject,(HANDLE,DWORD));
API(BOOL,PostMessageW,(HWND,DWORD,WPARAM,LPARAM));
/* Widget host / cross-process docking */
API(DWORD,GetProcessId,(HANDLE));
API(HWND,FindWindowExW,(HWND,HWND,const WCHAR*,const WCHAR*));
API(HWND,SetParent,(HWND,HWND));
API(HWND,GetParent,(HWND));
API(BOOL,IsWindow,(HWND));
API(ULONG_PTR,SetTimer,(HWND,ULONG_PTR,unsigned,void*));
API(BOOL,KillTimer,(HWND,ULONG_PTR));
API(LONG,CreateCoreWebView2EnvironmentWithOptions,(const WCHAR*,const WCHAR*,void*,void*));
API(BOOL,ClientToScreen,(HWND,POINT*));
API(BOOL,IsWindowVisible,(HWND));
API(BOOL,IsIconic,(HWND));
#endif
