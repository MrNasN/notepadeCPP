@echo off
if not exist build mkdir build

echo [1/2] Building Console OS Engine Tester...
g++ -std=c++17 -Wall -Wextra -Iinclude tests\test_os_engine.cpp src\StringUtils.cpp src\OSLogger.cpp src\OSFileManager.cpp src\DocumentState.cpp src\AutoSaveWorker.cpp -o build\test_os_engine.exe
if %errorlevel% neq 0 (
    echo CONSOLE TEST BUILD FAILED!
    exit /b 1
)

echo [2/2] Building Mini Notepad GUI...
g++ -std=c++17 -Wall -Wextra -Iinclude src\*.cpp -o build\MiniNotepad.exe -lgdi32 -lcomdlg32 -lcomctl32 -luser32 -mwindows
if %errorlevel% neq 0 (
    echo GUI BUILD FAILED!
    exit /b 1
)

echo BOTH BUILDS SUCCEEDED!
