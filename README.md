# MicroChat

<img width="506" height="313" alt="image" src="https://github.com/user-attachments/assets/2cb991f4-f0e3-4d4f-8301-1814831c30e8" />

**MicroChat** is an open-source, ultra-light chat framework written in pure C using Win32 API. 
No heavy libraries and extra dependencies.

## Project Status:
MicroChat is feature-complete and frozen.

No new features are planned. The project remain available as a lightweight starting point for building custom chat apps.

## Features
- No external dependencies: Uses the standard Win32 API and WinSock.
- Lightweight: Builds into a single executable with a small memory footprint.
- Pure C: Written entirely in C without third-party libraries.
- Open-source: The source code is available to inspect, modify, and extend.
- Wide compatibility: Designed to run on both legacy and modern Windows versions.

## Security Notice:
MicroChat sends messages in plain text. It does not provide encryption, peer authentication, or protection against network interception.

Avoid sending sensitive information over untrusted networks.

If you plan to use MicroChat in a production application, implement proper encryption and protocol validation before deployment.

## Keyboard Shortcuts
| Shortcut | Action |
|---|---|
| `Tab` | Move to the next UI control |
| `Shift + Tab` | Move to the previous UI control |
| `Ctrl + A` | Select all text |
| `Enter` | Send a message |
| `Shift + Enter` | Insert a new line |
| `Esc` | Clear the message input field |

## Requirements
- Compiler: GCC/MinGW-w64. Recommended for building MicroChat.
- Resource editor: Resource Hacker (optional). Useful for changing the embedded icon, dialog resources, and version information.
- Basic Skills:
  - Familiarity with CMD or command-line navigation.
  - Intermediate knowledge of C, Win32 API, and WinSock.
- Build environment: Windows Vista or newer. Windows 7, 10, or 11 are recommended for the build tools.
- Testing environment: Virtual machines are useful for testing compatibility across Windows 2000, XP, 7, and newer versions. Actual compatibility depends on the APIs used by the application.

## Use Cases
1. Base for custom chat applications: Adapt the port and interface to build your own messenger.
2. Learning Win32 and Winsock: Explore a compact example of TCP sockets, threading, and Win32 UI development.
3. Embedded chat: Add a simple chat interface to an existing application or tool.
4. Legacy system development: Use the framework as a starting point for applications targeting older Windows versions.
5. Educational projects: Study how a basic chat application is structured and how its components work together.
6. Rapid prototyping: Experiment with network communication and UI logic without building an entire application from scratch.

## Compiling (using gcc with MinGW-w64)

### 1. Compiling the Code
- Download or clone the repository.
- Run `build.bat`.
- Make sure GCC is available in your PATH.

### 2. Customization (optional)
You can use Resource Hacker to modify the compiled executable.

- Change the application icon (Action -> Add an Image or Other Binary Resource).
- Add or edit version information (Action -> Add using Script Template).
- Modify other embedded resources as needed.

## 3. Extend MicroChat
Use MicroChat as a starting point for your own application:
1. Copy the source files into your project.
2. Adapt the code by changing the port, replacing the UI (Qt, WPF, or console), or stripping out components you don't need.
3. Add your own protocol, encryption, or binary data handling.
4. Build and deploy using GCC, MSVC, or another compatible toolchain.

## Looking for More Details?
See DOCS.md for information about the internal architecture, threading model, network protocol, and implementation details.

## License
MicroChat is distributed under the MIT License.

---

*Created by WinXP655, 2025-2026*
