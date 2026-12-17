#ifndef DEBUG_H
#define DEBUG_H
#include "microchat.h"
#include <tlhelp32.h>
#include <psapi.h>
#include <string.h>
#include <stdio.h>
void ShowDebugInfo(void);
void ShowProcessInfo(HWND hWnd);
void TriggerCrash(void);
#endif