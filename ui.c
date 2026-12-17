// Module: User Interface (ui.c)
// Part of MicroChat: https://github.com/WinXP655/microchat
#include "microchat.h"

HWND hEdit = NULL;
HWND hSendBtn = NULL;
HWND hMsgDisplay = NULL;
HWND hWndGlobal = NULL;
WNDPROC oldEditProc = NULL;
WNDPROC oldDisplayProc = NULL;
HFONT hFont = NULL;
HFONT hFontBold = NULL;

static LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
static LRESULT CALLBACK EditProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
static void CreateAppFonts(HWND hWnd);
static void CreateAppControls(HWND hWnd);
static void ResizeMainWindow(HWND hWnd, int width, int height);
static BOOL ValidateAndSetIP(HWND hwnd);

void ShowMainWindow(HINSTANCE hInstance, int nCmdShow) {
	WNDCLASSW wc = {0};
	wc.lpfnWndProc = WndProc;
	wc.hInstance = hInstance;
	wc.lpszClassName = L"MicroChatWndClass";
	wc.hIcon = LoadIconW(NULL, IDI_APPLICATION); // Generic application icon
	wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
	RegisterClassW(&wc);

	wchar_t title[128];
	swprintf(title, sizeof(title) / sizeof(wchar_t), L"MicroChat - %ls", peer_name);
	title[sizeof(title) / sizeof(wchar_t) - 1] = L'\0';
	
	HWND hWnd = CreateWindowW(L"MicroChatWndClass", title,
		WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX | WS_THICKFRAME | WS_MAXIMIZEBOX,
		CW_USEDEFAULT, CW_USEDEFAULT, DEFAULT_WIN_WIDTH, DEFAULT_WIN_HEIGHT,
		NULL, NULL, hInstance, NULL);

	// Here using ExitProcess because this event is critical.
	// CreateWindow failing is very rare but non-zero chance.
	if (!hWnd) {
		MessageBoxW(NULL, L"Failed to create main window.", L"MicroChat", MB_OK);
		ExitProcess(1);
	}

	hWndGlobal = hWnd;
	ShowWindow(hWnd, nCmdShow);
	UpdateWindow(hWnd);
}

static void CreateAppFonts(HWND hWnd) {
	(void)hWnd;

	HDC hdc = GetDC(hWnd);
	int dpi = GetDeviceCaps(hdc, LOGPIXELSY);
	ReleaseDC(hWnd, hdc);

	// Use MS Shell Dlg to let Windows select a sustainable system font.
	// A negative lfHeight specifies the character height rather than the font cell height.
	LOGFONTW lf = {0};
	lf.lfHeight = -MulDiv(8, dpi, 72);
	lf.lfWeight = FW_NORMAL;
	lf.lfCharSet = DEFAULT_CHARSET;
	lf.lfQuality = DEFAULT_QUALITY;
	lf.lfPitchAndFamily = DEFAULT_PITCH | FF_DONTCARE;
	wcscpy(lf.lfFaceName, L"MS Shell Dlg");

	// Regular
	hFont = CreateFontIndirectW(&lf);

	// Bold
	lf.lfWeight = FW_BOLD;
	hFontBold = CreateFontIndirectW(&lf);
}

static void CreateAppControls(HWND hWnd) {
	hMsgDisplay = CreateWindowW(
		L"EDIT", L"",
		WS_CHILD | WS_VISIBLE | WS_BORDER | WS_TABSTOP | WS_VSCROLL |
		ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL,
		0, 0, 520, 240,
		hWnd, (HMENU)ID_MSG_DISPLAY, NULL, NULL
	);

	hEdit = CreateWindowW(
		L"EDIT", L"", 
		WS_CHILD | WS_VISIBLE | WS_BORDER | WS_TABSTOP |
		ES_MULTILINE | ES_WANTRETURN | WS_VSCROLL,
		0, 240, 430, 30,
		hWnd, (HMENU)ID_EDIT, NULL, NULL);

	hSendBtn = CreateWindowW(
		L"BUTTON", L"Send", 
		WS_CHILD | WS_VISIBLE | WS_TABSTOP |
		BS_PUSHBUTTON,
		430, 240, 60, 40,
		hWnd, (HMENU)ID_SEND, NULL, NULL);

	SendMessageW(hMsgDisplay, WM_SETFONT, (WPARAM)hFont, TRUE);
	SendMessageW(hEdit, WM_SETFONT, (WPARAM)hFont, TRUE);
	SendMessageW(hSendBtn, WM_SETFONT, (WPARAM)hFontBold, TRUE);

	// Subclass the edit control to handle custom keyboard shortcuts.
	SetLastError(0);
	oldEditProc = (WNDPROC)SetWindowLongPtrW(hEdit, GWLP_WNDPROC, (LONG_PTR)EditProc);
	oldDisplayProc = (WNDPROC)SetWindowLongPtrW(hMsgDisplay, GWLP_WNDPROC, (LONG_PTR)EditProc);
}

static void ResizeMainWindow(HWND hWnd, int width, int height) {
	(void)hWnd;
	int edit_height = 30;
	int send_width = 60;

	SetWindowPos(hMsgDisplay, NULL, 0, 0, width, height - edit_height, SWP_NOZORDER);
	SetWindowPos(hEdit, NULL, 0, height - edit_height, width - send_width, edit_height, SWP_NOZORDER);
	SetWindowPos(hSendBtn, NULL, width - send_width, height - edit_height, send_width, edit_height, SWP_NOZORDER);
}

void CleanupGdi(void) {
	if (hFont) {
		DeleteObject(hFont);
		hFont = NULL;
	}

	if (hFontBold) {
		DeleteObject(hFontBold);
		hFontBold = NULL;
	}
}

static LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
	switch (msg) {
		case WM_CREATE:
			CreateAppFonts(hWnd);
			CreateAppControls(hWnd);
			return 0;

		case WM_COMMAND:
			if (LOWORD(wParam) == ID_SEND) {
				SendCurrentMessage(hWnd);
				SetFocus(hEdit);
			}
			return 0;

		case WM_CLOSE:
			Disconnect();
			return 0;

		case WM_DESTROY:
			CleanupGdi();
			CleanupAndExit();
			return 0;

		case WM_SIZE:
			ResizeMainWindow(hWnd, LOWORD(lParam), HIWORD(lParam));
			return 0;

		case WM_SETFOCUS:
			SetFocus(hEdit);
			break;

		case WM_APP_ADDMSG: {
			wchar_t* m = (wchar_t*)lParam;
			if (m) {
				AddMessage(m);
				free(m);
			}
			return 0;
		}
	}
	return DefWindowProcW(hWnd, msg, wParam, lParam);
}

static LRESULT CALLBACK EditProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	WNDPROC oldProc = (hWnd == hEdit) ? oldEditProc : oldDisplayProc;

	if (uMsg == WM_CHAR) {
		if (wParam == 1 && (GetKeyState(VK_CONTROL) & 0x8000)) return 0;
		if (wParam == VK_TAB) return 0;

		if (wParam == VK_RETURN && !(GetAsyncKeyState(VK_SHIFT) & 0x8000)) {
			if (hWnd == hEdit && (GetKeyState(VK_SHIFT) & 0x8000)) {
				return CallWindowProcW(oldProc, hWnd, uMsg, wParam, lParam);
			}
			return 0;
		}
	}

	if (uMsg == WM_GETDLGCODE) {
		return DLGC_WANTCHARS | DLGC_WANTARROWS | DLGC_WANTMESSAGE;
	}

	if (uMsg == WM_KEYDOWN) {
		if (wParam == 'A' && (GetKeyState(VK_CONTROL) & 0x8000)) {
			SendMessageW(hWnd, EM_SETSEL, 0, -1);
			return 0;
		}

		// UI navigation via Tab key.
		if (wParam == VK_TAB) {
			HWND hNext = GetNextDlgTabItem(GetParent(hWnd), hWnd, GetKeyState(VK_SHIFT) & 0x8000);
			if (hNext) SetFocus(hNext);
			return 0;
		}

		// Escape to clear message input.
		if (wParam == VK_ESCAPE) {
			if (hWnd == hEdit) {
				SetWindowTextW(hEdit, L"");
				return 0;
			}
			return CallWindowProcW(oldProc, hWnd, uMsg, wParam, lParam);
		}

		// Send on Enter; use Shift+Enter to insert a newline.
		if (wParam == VK_RETURN) {
			if (hWnd == hEdit) {
				if (GetAsyncKeyState(VK_SHIFT) & 0x8000) {
					return CallWindowProcW(oldEditProc, hWnd, uMsg, wParam, lParam);
				} else {
					PostMessageW(GetParent(hWnd), WM_COMMAND, MAKEWPARAM(ID_SEND, 0), 0);
					return 0;
				}
			}
		}

		// Debug-only shortcuts; these handlers are excluded from release builds.
		if (hWnd == hEdit && GetKeyState(VK_CONTROL) & 0x8000 && (GetKeyState(VK_SHIFT) & 0x8000)) {
			switch (wParam) {
				case 'D': 
					ShowDebugInfo(); 
					return 0;
				
				case 'C':
					TriggerCrash();
					return 0;
				
				case 'P':
					ShowProcessInfo(hWnd);
					return 0;
			}
		}
	}

	return CallWindowProcW(oldProc, hWnd, uMsg, wParam, lParam);
}

static BOOL ValidateAndSetIP(HWND hwnd) {
	wchar_t ip[16];
	GetDlgItemTextW(hwnd, IDC_IP, ip, sizeof(ip) / sizeof(wchar_t));

	wchar_t* p = Trim(ip);

	if (*p == L'\0') {
		MessageBoxW(hwnd, L"Please enter a server IP.", L"MicroChat", MB_OK);
		return FALSE;
	}

	int octets[4];
	int valid = (swscanf(p, L"%d.%d.%d.%d", &octets[0], &octets[1], &octets[2], &octets[3]) == 4);

	if (valid) {
		for (int i = 0; i < 4; i++) {
			if (octets[i] < 0 || octets[i] > 255) {
				valid = 0;
				break;
			}
		}
	}

	if (!valid) {
		MessageBoxW(hwnd, L"Invalid IP address.\nExample: 192.168.1.100", L"MicroChat", MB_OK);
		return FALSE;
	}

	wcscpy(server_ip, p);
	server_ip[sizeof(server_ip) / sizeof(wchar_t) - 1] = L'\0';
	return TRUE;
}

INT_PTR CALLBACK ConnectDialogProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
	(void)lParam;

	switch (msg) {
		case WM_INITDIALOG:
			SetFocus(GetDlgItem(hwnd, IDC_IP));
			return TRUE;

		case WM_COMMAND:
			switch (LOWORD(wParam)) {
				case IDOK:
					if (!ValidateAndSetIP(hwnd)) {
						SetFocus(GetDlgItem(hwnd, IDC_IP));
						return TRUE;
					}
					EndDialog(hwnd, IDOK);
					return TRUE;

				case IDCANCEL:
					EndDialog(hwnd, IDCANCEL);
					return TRUE;
			}
			return TRUE;
	}

	return FALSE;
}

// Queue a message for processing by the UI thread.
void UIAddMessage(const wchar_t* msg) {
	if (!hWndGlobal || !msg) return;
	wchar_t* copy = _wcsdup(msg);
	if (!copy) return;
	if (!PostMessageW(hWndGlobal, WM_APP_ADDMSG, 0, (LPARAM)copy)) free(copy);
}

// GetDefaultIP() may return 0.0.0.0 if no usable local address is detected.
DWORD WINAPI ShowServerIpMessage(LPVOID lpParam) {
	(void)lpParam;

	wchar_t buffer[128];
	swprintf(buffer, sizeof(buffer) / sizeof(wchar_t),
		L"Host IP: %ls\n"
		L"Share this IP with others for connection.",
		server_ip);
	buffer[sizeof(buffer) / sizeof(wchar_t) - 1] = L'\0';

	MessageBoxW(NULL, buffer, L"MicroChat", MB_OK);
	return 0;
}