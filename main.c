// MicroChat by WinXP655
// Minimal chat framework written in pure C.
// Official repository: https://github.com/WinXP655/microchat.
// MIT License - free to use, modify and distribute.

#include "microchat.h"

static LONG WINAPI CrashHandler(EXCEPTION_POINTERS* ExceptionInfo);

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR lpCmdLine, int nCmdShow) {
	(void)hPrevInstance;
	(void)lpCmdLine;

	SetUnhandledExceptionFilter(CrashHandler);

	int mode = MessageBoxW(NULL,
		L"Start MicroChat as:\n"
		L"Yes - Chat Host\n"
		L"No - Chat Client\n"
		L"Cancel - Exit",
		L"MicroChat",
		MB_YESNOCANCEL);

	if (mode == IDCANCEL) return 0;
	is_server = (mode == IDYES);

	if (is_server) {
		if (!InitializeNetwork(true, hInstance, nCmdShow)) return 0;
	} else {
		INT_PTR dlg = DialogBoxParamW(hInstance, MAKEINTRESOURCEW(1), NULL, ConnectDialogProc, 0);

		// DialogBoxParamW returns -1 if the dialog could not be created.
		if (dlg == -1) {
			MessageBoxW(NULL, L"Could not load connection dialog.", L"MicroChat", MB_OK);
			return 0;
		}

		if (dlg != IDOK) return 0;
		if (!InitializeNetwork(false, hInstance, nCmdShow)) return 0;
	}

	MSG msg;
	while (GetMessageW(&msg, NULL, 0, 0)) {
		if (!IsDialogMessageW(hWndGlobal, &msg)) {
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
	}

	return msg.wParam;
}

static LONG WINAPI CrashHandler(EXCEPTION_POINTERS* ExceptionInfo) {
	DWORD code = 0;
	void* address = NULL;

	if (ExceptionInfo && ExceptionInfo->ExceptionRecord) {
		code = ExceptionInfo->ExceptionRecord->ExceptionCode;
		address = ExceptionInfo->ExceptionRecord->ExceptionAddress;
	}

	wchar_t msg[128];
	swprintf(msg, sizeof(msg) / sizeof(wchar_t), L"Critical error!\nCode: 0x%08lX\nAddress: %p", code, address);
	MessageBoxW(NULL, msg, L"MicroChat", MB_OK | MB_ICONERROR);

	HANDLE hFile = CreateFileW(L"crashlog.txt", FILE_APPEND_DATA, FILE_SHARE_READ, NULL, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);

	if (hFile != INVALID_HANDLE_VALUE) {
		time_t now = time(NULL);
		struct tm time_info;
		char time_str[32] = "Unknown time";

		if (localtime_s(&time_info, &now) == 0) {
			strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", &time_info);
		}

		wchar_t buffer[128];
		int len = swprintf(buffer, sizeof(buffer) / sizeof(wchar_t), L"[%hs] Crash: 0x%08lX at %p\r\n", time_str, code, address);

		if (len > 0 && len < (int)(sizeof(buffer) / sizeof(wchar_t))) {
			char utf8_buffer[256];

			int utf8_len = WideCharToMultiByte(CP_UTF8, 0, buffer, len, utf8_buffer, sizeof(utf8_buffer), NULL, NULL);

			if (utf8_len > 0) {
				DWORD written;

				if (!WriteFile(hFile, utf8_buffer, (DWORD)utf8_len, &written, NULL)) {
					DWORD err = GetLastError();

					wchar_t crashlog_err[128];
					swprintf(crashlog_err, sizeof(crashlog_err) / sizeof(wchar_t), L"WriteFile failed: %lu.\nCrash report was not saved.", err);
					MessageBoxW(NULL, crashlog_err, L"MicroChat", MB_OK);
				}
			}
		}

		CloseHandle(hFile);
	}

	return EXCEPTION_EXECUTE_HANDLER;
}