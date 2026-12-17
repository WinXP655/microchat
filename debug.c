// Module: Debug Menu (debug.c)
// Part of MicroChat: https://github.com/WinXP655/microchat
#include "debug.h"
#include "microchat.h"

typedef VOID (WINAPI *LPFN_GETNATIVESYSTEMINFO)(LPSYSTEM_INFO);
typedef BOOL (WINAPI *LPFN_GETPROCESSHANDLECOUNT)(HANDLE hProcess, PDWORD pdwHandleCount);

#ifdef _DEBUG
static void GetCompatibleSystemInfo(SYSTEM_INFO* system_info);
#endif

// Collect basic system information for debugging.
void ShowDebugInfo(void) {
#ifdef _DEBUG
	wchar_t buffer[512];
	int pos = 0;
	int n;

#define APPEND(...) \
	do { \
		n = swprintf(buffer + pos, sizeof(buffer) / sizeof(wchar_t) - pos, __VA_ARGS__); \
		if (n < 0) goto done; \
		pos += n; \
	} while (0)

	wchar_t exe_path[MAX_PATH];
	GetModuleFileNameW(NULL, exe_path, MAX_PATH);
	APPEND(L"Executable Path: %ls\n\n", exe_path);

	OSVERSIONINFOEXW osvi = {0};
	osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOEXW);
	GetVersionExW((OSVERSIONINFOW*)&osvi);

	SYSTEM_INFO si;
	GetCompatibleSystemInfo(&si);
	const wchar_t* arch = L"Unknown";
	if (si.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_AMD64) arch = L"x64";
	else if (si.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_INTEL) arch = L"x86";
	else if (si.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_ARM) arch = L"ARM";
	else if (si.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_ARM64) arch = L"ARM64";

	APPEND(L"OS Version: %d.%d\n", osvi.dwMajorVersion, osvi.dwMinorVersion);
	APPEND(L"OS Build: %d\n", osvi.dwBuildNumber);
	APPEND(L"OS Architecture: %ls\n", arch);

	APPEND(L"\nis_running: %d\n", is_running);
	APPEND(L"is_server: %d\n", is_server);
	APPEND(L"computer_name: %ls\n", computer_name);
	APPEND(L"server_ip: %ls\n", server_ip);
	APPEND(L"peer_ip: %ls\n", peer_ip);
	APPEND(L"peer_name: %ls\n", peer_name);

done:
	MessageBoxW(NULL, buffer, L"MicroChat Debug - Internal Stats", MB_OK);
#undef APPEND
#endif
}

#ifdef _DEBUG
static DWORD GetProcessThreadCount(DWORD process_id) {
    DWORD count = 0;
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);

    if (snapshot == INVALID_HANDLE_VALUE)
        return 0;

    THREADENTRY32 entry = {0};
    entry.dwSize = sizeof(entry);

    if (Thread32First(snapshot, &entry)) {
        do {
            if (entry.th32OwnerProcessID == process_id)
                count++;
        } while (Thread32Next(snapshot, &entry));
    }

    CloseHandle(snapshot);
    return count;
}

static void GetCompatibleSystemInfo(SYSTEM_INFO* system_info) {
    HMODULE hKernel32 = GetModuleHandleW(L"kernel32.dll");
    FARPROC proc = GetProcAddress(hKernel32, "GetNativeSystemInfo");

    LPFN_GETNATIVESYSTEMINFO pGetNativeSystemInfo = NULL;
    if (proc != NULL) memcpy(&pGetNativeSystemInfo, &proc, sizeof(pGetNativeSystemInfo));

    if (pGetNativeSystemInfo != NULL) {
        pGetNativeSystemInfo(system_info);
    } else {
        GetSystemInfo(system_info);
    }
}

static BOOL GetCompatibleProcessHandleCount(HANDLE hProcess, PDWORD handle_count) {
    HMODULE hKernel32 = GetModuleHandleW(L"kernel32.dll");

    LPFN_GETPROCESSHANDLECOUNT pGetProcessHandleCount = (LPFN_GETPROCESSHANDLECOUNT)GetProcAddress(hKernel32, "GetProcessHandleCount");
    if (pGetProcessHandleCount) return pGetProcessHandleCount(hProcess, handle_count);

    *handle_count = 0;
    return FALSE;
}
#endif

void ShowProcessInfo(HWND hWnd) {
    (void)hWnd;

#ifdef _DEBUG
    HANDLE hProcess = GetCurrentProcess();
    DWORD process_id = GetCurrentProcessId();
    DWORD thread_count = GetProcessThreadCount(process_id);
    DWORD handle_count = 0;
    DWORD gdi_count;
    DWORD user_count;

    wchar_t image_path[MAX_PATH] = L"Unknown";
    wchar_t buffer[4096] = L"";
    wchar_t architecture[64] = L"Unknown";

    PROCESS_MEMORY_COUNTERS_EX pmc;
    SYSTEM_INFO system_info;

    int pos = 0;

#define APPEND(...) \
    pos += swprintf(buffer + pos, sizeof(buffer) / sizeof(wchar_t) - pos, __VA_ARGS__);

    GetModuleFileNameW(NULL, image_path, MAX_PATH);
    GetCompatibleSystemInfo(&system_info);

    if (sizeof(void*) == 8) {
        wcscpy(architecture, L"x64");
    } else {
        wcscpy(architecture, L"x86");
    }

    ZeroMemory(&pmc, sizeof(pmc));
    pmc.cb = sizeof(pmc);

    GetProcessMemoryInfo(hProcess, (PROCESS_MEMORY_COUNTERS*)&pmc, sizeof(pmc));
    BOOL handle_info_available = GetCompatibleProcessHandleCount(hProcess, &handle_count);

    gdi_count = GetGuiResources(hProcess, GR_GDIOBJECTS);
    user_count = GetGuiResources(hProcess, GR_USEROBJECTS);

    APPEND(L"Image Path: %ls\n\n", image_path);

    APPEND(L"PID: %lu\n", process_id);
    APPEND(L"Architecture: %ls\n", architecture);
    APPEND(L"Threads: %lu\n", thread_count);
    if (handle_info_available) {
    	APPEND(L"Handles: %lu\n\n", handle_count);
	} else {
    	APPEND(L"Handles: Unavailable\n\n");
	}

    if (GetProcessMemoryInfo( hProcess, (PROCESS_MEMORY_COUNTERS*)&pmc, sizeof(pmc))) {
        APPEND(L"Working Set: %llu KB\n", (unsigned long long)pmc.WorkingSetSize / 1024ULL);
        APPEND(L"Peak Working Set: %llu KB\n", (unsigned long long)pmc.PeakWorkingSetSize / 1024ULL);
        APPEND(L"Private Usage: %llu KB\n",(unsigned long long)pmc.PrivateUsage / 1024ULL);
        APPEND(L"Page Faults: %lu\n\n", pmc.PageFaultCount);
    } else {
        APPEND(L"Memory information unavailable\n\n");
    }

    APPEND(L"GDI Objects: %lu\n", gdi_count);
    APPEND(L"USER Objects: %lu\n", user_count);

    MessageBoxW(hWnd, buffer, L"MicroChat Debug - Process Info", MB_OK);

#undef APPEND
#endif
}

void TriggerCrash(void) {
#ifdef _DEBUG
	*(volatile int*)0 = 0;
#endif
}