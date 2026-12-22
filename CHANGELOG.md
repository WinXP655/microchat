**MicroChat (Current, 22 December 2026)**:
- Updated network documentation to clarify TCP byte-stream transmission and reception.

**MicroChat (17 December 2026)**:
- Replaced GDI Stats with Process Info (Ctrl+Shift+P).
- Removed unused hWnd argument from ShowDebugInfo.
- Made internal functions private.
- Fixed incorrect window procedure call in EditProc.
- Debug build now requires PSAPI library.
- Fixed Debug builds not running under Windows 2000.

**MicroChat (11 December 2026)**:
- Added check of WriteFile when writing crash log.
- Added Esc key to clear the message input.
- Added Tab key navigation between controls.
- Added build script release hash check.
- Added checking for unknown build args.
- Improved build script output consistency.

**MicroChat (30 November 2026)**:
- Removed obvious comments.
- Rewritten some comments.
- Added check for handle presence of fonts in CleanupGdi.
- Improved crash handler safety.
- Added microchat_dbg.exe to gitignore (so debug build will not be pushed to public).

**MicroChat (26 November 2026)**:
- Updated readme and documentation.

**MicroChat (22 November 2026)**:
- Removed previously removed /sym flag from build help.
- Added check for existence of files when /clean flag is used.
- Replaced "+ embedding debug symbols" with build type display.
- Simplified parameters output list.

**MicroChat (15 November 2026)**:
- Reduced buffer sizes. MinGW is counting in characters, not bytes, so buffers was oversized.\
  Debug info: 512 instead 2048\
  Errors and system messages: 128 instead 512\
  Main buffer: 4096 instead 8192\
  Computer name: 64 instead 256\
  Title bar text: 128 instead 256
- Fixed some magic numbers to "sizeof(...) / sizeof(wchar_t)".
- Fixed buffer overflow in GetDefaultIP.

**MicroChat (12 November 2026)**:
- Added documentation for internals.

**MicroChat (11 November 2026)**:
- Removed dublicate of closesocket call in CleanupAndExit.
- Replaced direct change of is_running in CleanupAndExit to InterlockedExchange.
- Added microchat_dbg.exe to /clean delete list.
- Removed resetting timeout from server code (source of deadlocks).
- Added timeout to client side receive.
- Added showing error code when connection lost.
- Added crash handler (instead using default Windows Error Reporting).
- Moved getting local computer name to InitializeNetwork.
- Added Ctrl+Shift+C (Crash) and Ctrl+Shift+G (GDI Stats) to debug features.
- Moved debug info to Ctrl+Shift+D.

**MicroChat (6 November 2026)**:
- Replaced magic numbers with defines.
- Replaced hardcoded window size with DEFAULT_WIN_WIDTH and DEFAULT_WIN_HEIGHT macros.
- Fixed playing default beep while using Ctrl+A.
- Extracted IP validation from ConnectDialogProc into a separate ValidateAndSetIP.
- Removed redundant is_running check inside ReceiveMessages loop.
- Replaced direct is_running access with InterlockedExchange / InterlockedCompareExchange.
- Added Trim helper for trimming spaces, tabs, CR and LF from both ends.
- Added TrimIncompleteUTF8 helper for trimming incomplete UTF-8 at buffer end.
- Changed is_running type from int to volatile LONG.

Build script updates:
- Renamed debug build to microchat_dbg.exe
- Dialog is now compiled as Unicode instead ANSI.

**MicroChat (17 October 2026)**:
- Fixed recursive AddMessage call.
- Added setting subsystem version to 5.0 (Windows 2000) in build script.
- Added WaitForSingleObject to CleanupAndExit using method that doesn't hang app.
- Added check for connect and getsockname in GetDefaultIP.
- Replaced ExitProcess with returning false.
- Simplified InitializeNetwork mode choice.
- StartServer and StartClient changed to bool.
- Added setting 5 seconds timeout to server side.
- Added setting client_socket to INVALID_SOCKET after closesocket.
- Added check of MultiByteToWideChar.
- Removed unused server_ip_global.
- Replaced direct AddMessage with wrapper UIAddMessage.

**MicroChat (9 October 2026)**:
- Added loop exit in accept error loop.
- Added a 100ms timeout before trying accept again in StartServer().
- Fixed wcscpy in StartClient() without size check.
- Added truncating large message in AddMessage().
- Added _WIN32_WINNT define to start of header file.
- Added checking getsockname() result in StartClient().
- Added explicit wchar.h header for wide functions.
- Added truncating long message instead preventing showing.
- Added suppressing Tab and Enter as characters.

**MicroChat (21 September 2026)**:
- Separated large parts of some functions into smaller functions.\
  InitializeNetwork -> InitializeNetwork, StartServer, StartClient\
  WndProc -> WndProc, CreateAppFonts, CreateAppControls, CleanupGdi, ResizeMainWindow
- Removed error message for listen, subclassing.
- Added optimization flags: -Os -ffunction-sections -fdata-sections

**MicroChat (5 September 2026)**:
- Fixed some static sizes in swprintf.
- Removed unneeded extra tab char in main.c.
- Enlarged buffer for send message error from 32 chars to 256 chars.

**MicroChat (27 August 2026)**:
- Added debug information.\
  To display it, compile it with /dbg flag.\
  After compile, press Ctrl+D when in message edit.
- Removed /sym flag - /dbg includes /sym functionality + extra menu.
- Renamed variables to single style.
- Added "void" arg to functions which do not accept args.
- Removed unused IsWindow call from AddMessage.

**MicroChat (26 July 2026)**:
- Added .gitignore.
- Added /clean, /sym, /help to build system.\
(updated only build system, no main code update)

**MicroChat (18 July 2026):**:
- isRunning is now bool.
- Removed dublicating code.
- Replaced all ANSI functions with Unicode.
- Removed Windows 9x compatibility code.
- Buffer is 8192 characters because of Unicode.
- Separated single monolithic code into separated parts.
- Added display and send message length limit.
- Introduced automatic build system.

**MicroChat (8 July 2026)**:
- Renamed functions to be more readable.
- Removed unused hwnd_global from CleanupAndExit.
- Added more comments.
Last version for Windows 9x.

**MicroChat (15 June 2026)**:
- Added "MicroChat - " to title instead just peer name.
- Replaced explicit A (GetComputerNameA) variations to generic (GetComputerName).

**MicroChat (2 April 2026)**:
- Text trimming extended from just caret and newline to caret, newline, tab, space.

**MicroChat (27 May 2026)**:
- Added comments.

**MicroChat (21 May 2026)**:
- Added error handling when main window failed to create.
- Added error handling when subclass failed.
- Added error handling when message receiver failed to start.

**MicroChat (18 May 2026)**:
- Removed MB_ICONERROR.
- Compacted code a bit.

**MicroChat (14 February 2026)**:
- sprintf replaced with snprintf.
- strcpy replaced with strncpy.
- Added check for recv length.
- Messages longer than 4095 characters no longer displayed.
- Mostly security update.
- First version to be opened to public access.

*Versons below was private releases*

**MicroChat (20 January 2026)**:
- Added sleep to allow ReceiveMessages to exit.
- Added error handling for send.

**MicroChat (15 January 2026)**:
- Initial release: GUI, Error Handling, Raw TCP Pipe
- Wasn't open to public yet.
