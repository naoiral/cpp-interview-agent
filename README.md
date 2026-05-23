# Pure C++17 AI Interview Practice Agent

A lightweight, dependency-free AI interview practice agent written in pure C++17, built for your portfolio.

---

## ✨ Key Features
- **Pure C++17 Implementation**: No Python, no external libraries, no heavy frameworks
- **Native Windows HTTP**: Uses WinHTTP API for direct API communication
- **ReAct Architecture**: LLM-driven autonomous reasoning and tool execution
- **Function Calling Support**: Structured interview flow with 5 built-in tools
- **C++17 Modern Features**: Smart pointers, RAII, and standard algorithms
- **CMake + Makefile Build System**: Professional cross-platform configuration

---

## 🛠 Tech Stack
| Component | Technology |
|-----------|------------|
| Language | C++17 |
| Build System | CMake 3.16+ / Makefile |
| HTTP Client | WinHTTP (Windows Native) |
| JSON Parser | Custom lightweight parser |
| Architecture | ReAct Agent, Function Calling |

---

## 🚀 Quick Start

### 1. Prerequisites
- Windows 10/11 (WinHTTP is native)
- CMake 3.16+
- MSVC 2022 or compatible C++ compiler

### 2. Build
```bash
mkdir build && cd build
cmake ..
cmake --build .翻一下
