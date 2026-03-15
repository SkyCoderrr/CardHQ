# Build Toolchain Paths

This repo is currently building on this machine with the following Windows toolchain paths.

## Required executables

- `cmake.exe`
  - `C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe`
- `ninja.exe`
  - `C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\IDE\CommonExtensions\Microsoft\CMake\Ninja\ninja.exe`
- `g++.exe`
  - `C:\Qt\Tools\mingw1310_64\bin\g++.exe`

## Required PATH entries before build

These were needed for successful compile/link steps:

- `C:\Qt\Tools\mingw1310_64\bin`
- `C:\Qt\6.10.2\mingw_64\bin`

Recommended PowerShell setup for the current session:

```powershell
$env:PATH='C:\Qt\Tools\mingw1310_64\bin;C:\Qt\6.10.2\mingw_64\bin;' + $env:PATH
```

## Repo paths used for build

- Repo root
  - `C:\Users\sky20\Documents\Cards`
- Main CMake file
  - `C:\Users\sky20\Documents\Cards\CMakeLists.txt`
- Active build directory
  - `C:\Users\sky20\Documents\Cards\build-vscode-mingw`

## Known working build commands

From `C:\Users\sky20\Documents\Cards`:

Build core library:

```powershell
& 'C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe' --build 'C:\Users\sky20\Documents\Cards\build-vscode-mingw' --target CardHQCore
```

Build app:

```powershell
& 'C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe' --build 'C:\Users\sky20\Documents\Cards\build-vscode-mingw' --target CardHQApp
```

Build both:

```powershell
& 'C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe' --build 'C:\Users\sky20\Documents\Cards\build-vscode-mingw' --target CardHQCore CardHQApp
```

## Notes

- If `CardHQApp.exe` is running, the final link step can fail with `Permission denied`.
- The Qt-generated helper batch file currently present in the build tree is:
  - `C:\Users\sky20\Documents\Cards\build-vscode-mingw\.qt\bin\qt_setup_tool_path.bat`
- That helper currently prepends:
  - `C:\Qt\6.10.2\mingw_64\bin`

## Purpose

Future Codex threads can read this file first instead of rediscovering the local compiler and build-tool paths.
