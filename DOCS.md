# MicroChat - Technical Architecture
This document covers how MicroChat works internally, including its module structure, threading model, and network protocol. For user-facing features, build instructions, and project history, see README.md and CHANGELOG.md.

## Code Organization
MicroChat is written in pure C and split into modules, with each file handling a specific part of the application. The project builds into a single portable `.exe` and relies only on the standard Win32 API and Winsock libraries.

| File | Responsibility |
| :--- | :--- |
| `main.c` | Application entry point (`wWinMain()`), `CrashHandler()`, and Host/Client mode selection. |
| `network.c` | WinSock initialization, server and client logic, receive thread, and message sending. |
| `ui.c` | Window class, controls, message loop, dialogs, and UI proxy. |
| `utils.c` | Shared helpers for IP detection, string handling, and application cleanup. |
| `debug.c` | Debug-only features, including crash testing, GDI count, and internal state. |

## Threading and Synchronization
MicroChat uses two main threads, keeping network reception separate from UI handling:

1.  UI Thread: Owns the main window (`hWndGlobal`), handles user input and runs the message loop.
2.  Receive Thread: Created via `_beginthreadex()`. It waits for incoming data through `recv()` and forwards messages to UI.

Synchronization mechanisms:
- `is_running` is a `volatile LONG` accessed through `InterlockedCompareExchange()` and `InterlockedExchange()`. It allows the UI Thread to signal shutdown and the Receive Thread to check whether it should continue running.
- UI Proxy: The Receive Thread never accesses window handles directly. Instead, it calls `UIAddMessage()`, which duplicates the message string using `_wcsdup()` and posts it to the UI Thread through `PostMessage(WM_APP_ADDMSG, ...)`. The UI Thread then frees the allocated memory. This keeps UI operations on the correct thread and avoids cross-thread access issues.

## Network Protocol
MicroChat uses a simple TCP protocol without a handshake marker, message obfuscation, or length prefix.

### 1. Handshake
- Client: Connects to `PORT` (1723) and sends its `computer_name` encoded in UTF-8, including the null terminator (`\0`).
- Host: Accepts the connection, reads the client's name until the null terminator, and replies with its own `computer_name` in the same format.

### 2. Data Transfer
- Messages are encoded in UTF-8 without a null terminator.
- Format: `"<computer_name>: <message>"`.
- TCP boundaries are treated as message boundaries (one `send()` = one message). See Message Handling for details.
- `TrimIncompleteUTF8()` is called before `MultiByteToWideChar()` to avoid converting an incomplete multi-byte character at the end of received data.

### 3. Message Handling
MicroChat processes incoming data directly from the receive thread. Each successful `recv()` call is treated as one message and passed to the UI.

TCP is a byte stream and does not preserve application message boundaries:
- A message may arrive across multiple `recv()` calls.
- Multiple messages may arrive in a single `recv()` call.
- As a result, messages can be split or merged when displayed.

The current implementation does not use message framing to separate individual messages.

## Shutdown & Cleanup Sequence
`CleanupAndExit()` handles application shutdown and ensures the receive thread has stopped before its socket is closed.

1. The already_exiting flag is checked and set using `InterlockedExchange()` to prevent cleanup from running more than once, such as when handling both `WM_CLOSE` and `WM_DESTROY`.
2. `is_running` is set to `0`.
3. `shutdown(client_socket, SD_BOTH)` signals the socket.
4. `WaitForSingleObject(receive_thread, THREAD_WAIT_MS)` waits for the receive thread to exit.
5. `closesocket(client_socket)` closes the socket after the thread has finished.
6. `WSACleanup()` releases WinSock resources, and `PostQuitMessage()` ends the message loop.

## Built-in Safeguards
- `SO_RCVTIMEO`: Sets a 5-second receive timeout. This allows `recv()` to return periodically so the Receive Thread can check `is_running` instead of remaining blocked indefinitely.
- `CrashHandler`: Registered through `SetUnhandledExceptionFilter()`. It handles unhandled exceptions such as Access Violations and writes the exception code and address to `crashlog.txt`.

## Debug Mode (`_DEBUG`)
Debug features are available only in Debug builds. In Release builds, their functions are replaced with empty stubs using `#ifdef _DEBUG`.
- Hotkeys: Ctrl+Shift+D (Internal Stats), Ctrl+Shift+C (Crash), Ctrl+Shift+P (Process Info).
- Requirements: Build with `build.bat /dbg` to enable Debug mode and keep symbols.

Compatibility note: Handle count and Private Usage information are unavailable on Windows 2000 because the required APIs were introduced in Windows XP. All other Debug features remain available.

## Limitations by Design
- No protocol validation: The server accepts incoming data without checking its format or validating the sender. It expects the client to provide valid UTF-8 text. This means malformed or unexpected data may be passed further into message handling.
- Blocking UI on send: `SendCurrentMessage()` calls `send()` directly from the UI Thread. This is usually fast on a LAN, but an unresponsive connection can temporarily freeze the interface until `SO_SNDTIMEO` (if configured) or the operating system's TCP timeout takes effect.
- 1:1 Only: The server accepts a single client. There is no client list or message broadcasting.