# MicroChat

<img width="506" height="313" alt="image" src="https://github.com/user-attachments/assets/2cb991f4-f0e3-4d4f-8301-1814831c30e8" />

**MicroChat** is an open-source and ultra-light chat framework, written on pure C with raw WinAPI. 
No heavy libraries and extra dependencies.

## Project Status:
Project is feature-complete and frozen.\
No features are planned, but it serves as a stable, lightweight baseline and framework for chat applications.

## Features
- **No dependencies:** Works everywhere (Windows 2000 - Windows 11).
- **Lightweight:** Single-file executable, low memory footprint.
- **Pure C implementation:** No external libraries beyond standard Win32 API
- **Open source:** Fully transparent, easy to audit or extend.
- **Cross-version compatible:** Designed to run on legacy and modern systems.

## **Security Notice:**
MicroChat transmits all data in **plain text** by default.\
It does not provide encryption, peer authentication, or protection against network interception.\
Do not use MicroChat to transmit sensitive information over untrusted networks.

If you plan to use MicroChat for production, recommended to impement a real encryption and protocol.

## Keyboard Shortcuts
| Shortcut | Action |
|---|---|
| `Tab` | Move to the next UI control |
| `Shift + Tab` | Move to the previous UI control |
| `Ctrl + A` | Select all text |
| `Enter` | Send message |
| `Shift + Enter` | Insert a new line |
| `Esc` | Clear the message input field |

## Requirements
- **Compiler:** 
  - **GCC/MinGW-w64** (via MSYS2 or Cygwin) - recommended for MicroChat builds.
- **Resource Editing Tool:** 
  - **Resource Hacker** is optional and only needed if you want to edit the embedded icon/dialog after compiling.
- **Basic Skills:**
  - Knowledge of **CMD/CLI** navigation.
  - Intermediate understanding of **C programming, WinAPI and WinSock**.
- **Build Environment:**
  - Any **Windows OS** starting from Windows Vista (Win 7, 10, 11 recommended for build tools).
- **Testing Environment:**
  - Virtual Machines preferred: 2000, XP, 7 through 11.
  - Compatibility depends on the Windows API used by MicroChat.

## Use Cases
1. **Base for custom chat application**: Adapt the port, UI and build your own messenger.
2. **Learning Win32 and WinSock**: Minimal, readbale example of TCP sockets, threading and Win32 UI.
3. **Embedded chat in tools**: Add a simple chat window into your application.
4. **Legacy system development**: Works on Windows 2000 and newer.
5. **Educational projects**: Study how a chat framework works internally.
6. **Rapid prototyping**: Test network logic without writing full application.

## Compiling (using gcc from MinGW-w64 as example)

### 1. Compiling code
- Download or clone this repository.
- Run `build.bat`.\
  Make sure you have GCC in PATH.

### 2. Customization (optional)
Using Resource Hacker you also can add:
- Your icon (Action -> Add an Image or Other Binary Resource)
- Your version info (Action -> Add using Script Template)
- And anything else.

## 3. Extend MicroChat
Build anything from this raw engine:
1. **Copy** source code files into your project.
2. **Adapt**: Change the port, swap the UI (Qt/WPF/Console), or strip it for a library.
3. **Customize**: Implement your own protocol, encryption, or binary data handling.
4. **Build & Deploy**: Compile with GCC/MSVC and run anywhere.

## Looking for more details?
Check out DOCS.md for more information.

## License
This application is distributed under MIT license. Explore, learn, enhance.

---

*Created by WinXP655, 2025-2026*
