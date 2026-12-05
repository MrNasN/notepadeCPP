# Mini Notepad / Text Editor — Complete C++ & Operating Systems Project Plan

> **Course:** Operating Systems (`مشروع مقرر نظم التشغيل`) — Second Semester 2026  
> **Institution:** Sana'a University — Faculty of Computer & IT — IT Department (`جامعة صنعاء - كلية الحاسوب وتقنية المعلومات - قسم تكنولوجيا المعلومات`)  
> **Course Instructor:** Prof. Dr. Sharaf Al-Hamdi (`أ.د. شرف الحمدي`)  
> **Source Specification:** [مشروع_مقرر_نظم_التشغيل_Operating_System.pdf](./مشروع_مقرر_نظم_التشغيل_Operating_System.pdf)  
> **Target Language & Platform:** C++17 + Native Windows OS API (Win32) using MSYS2 `g++`

---

## Table of Contents

1. [Project Overview & PDF Specification Analysis](#1-project-overview--pdf-specification-analysis)
2. [Environment Analysis & C++ Architecture Decision](#2-environment-analysis--c-architecture-decision)
3. [Beginner's C++ & Operating Systems Crash Course](#3-beginners-c--operating-systems-crash-course)
4. [System Architecture & Visual Flowcharts (Start to End)](#4-system-architecture--visual-flowcharts-start-to-end)
5. [Project Folder Structure & File Responsibilities](#5-project-folder-structure--file-responsibilities)
6. [Detailed Module, Struct, & Function Blueprint](#6-detailed-module-struct--function-blueprint)
7. [Step-by-Step Implementation Plan (Phases 0 to 7)](#7-step-by-step-implementation-plan-phases-0-to-7)
8. [Testing Matrix & Edge-Case Verification](#8-testing-matrix--edge-case-verification)
9. [Report, Presentation, Oral Defense, & Submission Checklist](#9-report-presentation-oral-defense--submission-checklist)

---

## 1. Project Overview & PDF Specification Analysis

### 1.1 What This Project Is Really Graded On (15 Marks)

From pages 1 and 5 of `مشروع_مقرر_نظم_التشغيل_Operating_System.pdf`, the goal is **not** to build a full clone of Microsoft Notepad with fancy visuals alone. Instead, the project **must practically prove how an application communicates with the Operating System** to perform:

1. **File Management (`إدارة الملفات`)** — creating, opening, deleting, renaming, copying, and moving files.
2. **Read & Write I/O Operations (`عمليات القراءة والكتابة`)** — reading bytes/text from disk into memory and flushing modified buffers back to disk safely.
3. **File Permissions & Attributes (`صلاحيات الملفات`)** — detecting and respecting Read-Only (`للقراءة فقط`) files, handling access-denied errors (`ERROR_ACCESS_DENIED`), and viewing/modifying attributes.
4. **OS Error Handling (`معالجة الأخطاء`)** — inspecting kernel error codes (`GetLastError()`) and translating them into clear messages rather than crashing or failing silently.
5. **Background Threads (`الخيوط البرمجية / المهام الخلفية`)** — implementing **Auto-Save (`الحفظ التلقائي`)** in a background thread safely synchronized with the main thread.

> **Important Note from PDF Section 5:** Optional bonus features improve excellence marks, **but they never replace the 10 mandatory core functions.** Always finish and thoroughly test all core requirements + Auto-Save before adding bonus features.

---

### 1.2 Complete Requirement Traceability Matrix

Every requirement from the PDF mapped to the exact C++ module and Windows OS Service/API we will use:

| # | PDF Requirement (Arabic / English) | Required Behavior | OS Service / Win32 API Used | Priority |
|---|---|---|---|---|
| **1** | **إنشاء ملف جديد** (New File) | Create blank document; allow typing/editing; warn user if unsaved changes exist before discarding | `DocumentState` (`isDirty` check) + `MessageBoxW` | **Core** |
| **2** | **فتح ملف موجود** (Open Existing File) | Pick file from disk; read content into editor; handle missing/unopenable/permission errors; detect Read-Only | `GetOpenFileNameW`, `CreateFileW`, `ReadFile`, `GetFileAttributesW`, `GetLastError` | **Core** |
| **3** | **تحرير النص** (Text Editing) | Insert, modify, delete parts of text, **select text**, **Copy, Cut, Paste** | Win32 `EDIT` control + Windows Clipboard (`WM_COPY`, `WM_CUT`, `WM_PASTE` / `OpenClipboard`) | **Core** |
| **4** | **حفظ الملف** (Save File) | Write content to open file; verify write succeeded; show error if Read-Only, locked, or access denied | `CreateFileW` (`GENERIC_WRITE`), `WriteFile`, `FlushFileBuffers`, `CloseHandle` | **Core** |
| **5** | **الحفظ باسم** (Save As) | Save to new name & folder; ensure `.txt` extension if omitted | `GetSaveFileNameW` (`lpstrDefExt = L"txt"` + extension check) + `WriteFile` | **Core** |
| **6** | **إغلاق الملف أو البرنامج** (Close / Exit) | Safely close handles & stop threads; warn: *"توجد تعديلات لم يتم حفظها. هل تريد حفظ الملف قبل الإغلاق؟"* | `WM_CLOSE`, `MessageBoxW` (Yes/No/Cancel), `CloseHandle`, `std::thread::join()` | **Core** |
| **7** | **حذف ملف** (Delete File) | Choose file, show **confirmation prompt**, delete file, handle permission/in-use errors | `DeleteFileW`, `MessageBoxW` (`MB_YESNO \| MB_ICONWARNING`), `GetLastError` | **Core** |
| **8** | **إعادة تسمية ملف** (Rename File) | Pick existing file, enter new name, **verify no duplicate file already has that name**, rename | `GetFileAttributesW` (existence check) + `MoveFileExW` (without replace flag) | **Core** |
| **9** | **نسخ ملف أو نقله** (Copy or Move File) | PDF requires at least one — **we will implement BOTH**: Copy to new path & Move to another folder | `CopyFileW` (with overwrite check) + `MoveFileExW` (`MOVEFILE_COPY_ALLOWED`) | **Core** |
| **10** | **عرض معلومات الملف** (File Info / Properties) | Show Name, Full Path, Size, Type/Extension, Last Modified Date, and Status (Writable / Read-Only) | `GetFileAttributesW`, `GetFileSizeEx`, `GetFileTime`, `FileTimeToSystemTime`, `SystemTimeToTzSpecificLocalTime` | **Core** |
| **11** | **الحفظ التلقائي** (Auto-Save Thread — Sec. 1 #6 & Sec. 9) | Background thread saves dirty buffer periodically to `.autosave` / recovery file without freezing UI | `std::thread`, `std::mutex`, `std::condition_variable`, `std::atomic<bool>`, `GetCurrentThreadId` | **Core (OS)** |
| **B1** | **تسجيل العمليات** (Log File + Live OS Monitor) | Record every OS operation (timestamp, Win32 API, target file, result, `GetLastError`) in `notepad_os.log` & GUI drawer | `CreateFileW` (`FILE_APPEND_DATA`), `WriteFile`, `std::mutex` | **Bonus (High Value)** |
| **B2** | **قفل الملف** (File Locking) | Lock active file so external programs cannot modify/overwrite it while open (or demonstrate lock conflict!) | `CreateFileW` (`dwShareMode = FILE_SHARE_READ`) + `LockFileEx` / `UnlockFileEx` | **Bonus (High Value)** |
| **B3** | **عدّ الكلمات والحروف والأسطر** (Word/Char/Line Count) | Live counters in status bar | Pure C++ text scan on `DocumentState` | **Bonus (Easy)** |
| **B4** | **البحث والاستبدال** (Find & Replace) | Search forward/backward & replace single/all occurrences | Modeless/Modal Find & Replace dialog + `EM_SETSEL` / `EM_REPLACESEL` | **Bonus (Medium)** |
| **B5** | **التراجع والإعادة** (Undo / Redo) | Undo/Redo edits | `EM_UNDO` + custom snapshot stack for Redo | **Bonus (Easy/Med)** |
| **B6** | **نسخة احتياطية** (Backup `.bak`) | Automatically save `filename.txt.bak` before overwriting | `CopyFileW` | **Bonus (Easy)** |
| **B7** | **الملفات المفتوحة حديثاً** (Recent Files) | Remember last 5 opened file paths in `recent_files.cfg` | File I/O on startup/exit | **Bonus (Easy)** |
| **B8** | **تغيير الخط + الوضع الليلي** (Font + Dark Mode) | Choose font/size/color (`ChooseFontW`) and toggle dark/light theme (`WM_CTLCOLOREDIT`) | `ChooseFontW` (`commdlg.h`), GDI `CreateFontIndirectW`, `SetBkColor`, `SetTextColor` | **Bonus (Medium)** |
| **B9** | **التبويبات / الطباعة** (Tabs / Print) | Multi-document tabs or printing (`PrintDlgW`) | Optional Phase 6 stretch goal | **Bonus (Stretch)** |

---

## 2. Environment Analysis & C++ Architecture Decision

### 2.1 Verified Tools on Your Computer

An inspection of your current workspace and system confirmed:
- **Workspace Folder:** `C:\Users\User\Desktop\notepad` (currently contains `مشروع_مقرر_نظم_التشغيل_Operating_System.pdf`).
- **Compiler Installed:** `g++.exe (Rev7, Built by MSYS2 project) 16.2.0` at `C:\msys64\ucrt64\bin\g++.exe` (supports C++17 / C++20 / C++23).
- **Windows SDK Headers & Libraries Verified:**
  - `windows.h`, `commdlg.h`, `commctrl.h`
  - `libuser32.a`, `libgdi32.a`, `libcomdlg32.a`, `libcomctl32.a`
- **Editor Installed:** Visual Studio Code (`code`).

This means you **do not need to download or configure Qt, GTK, Boost, or CMake**! Everything compiles directly into a standalone Windows `.exe` with a single `g++` command.

---

### 2.2 Why "Layered C++17 + Native Win32 API" Is the Best Choice

| Approach | Pros | Cons for a Student | Verdict |
|---|---|---|---|
| **Option 1: Pure Console (`std::cin` / `std::cout`)** | Simple `while` loop menu | Text selection (`تحديد النص`) and Copy/Cut/Paste feel unnatural (require typing character index ranges); no file-picker dialog | Not ideal for a Notepad UX |
| **Option 2: Heavy GUI Library (Qt / wxWidgets)** | Very polished UI | Requires installing gigabytes of SDKs, learning Qt signals/slots/MOC, and Qt hides OS APIs behind `QFile` | Overkill + hides OS calls |
| **Option 3: Layered C++17 + Native Win32 API (Recommended)** | Uses **zero external libraries**, compiles with your existing `g++`, directly showcases OS System Calls (`CreateFileW`, `ReadFile`, `WriteFile`, `LockFileEx`, `GetLastError`), gives a **real Notepad GUI** with native text selection, Clipboard, and File Dialogs | Win32 GUI boilerplate (`WndProc`) can look scary if mixed with file logic | **BEST CHOICE** — because we isolate OS logic from GUI! |

### 2.3 Our Student-Friendly Strategy: "OS Engine First, GUI Second"

Instead of jumping straight into Windows GUI code, we separate the project into **4 clean layers**:
1. **Phases 1–4 (Pure C++ + OS APIs, tested in a simple Console Test Program):** You learn and test every Operating System call (`CreateFileW`, `ReadFile`, `WriteFile`, `DeleteFileW`, `GetFileAttributesW`, `std::thread`, `std::mutex`) one step at a time with plain `cout` output!
2. **Phase 5 (Attach the Native Win32 GUI):** Once your OS engine works 100%, we wrap it in a clean Windows Notepad window (`MainWindow`) with menus, dialogs, status bar, and a **Live OS Call Log Panel** so anyone watching sees the exact OS calls happening in real time.

This way, **you understand every single line of code** when answering oral defense questions (`أسئلة المناقشة`).

---

## 3. Beginner's C++ & Operating Systems Crash Course

Before writing code, here are the 7 core concepts you will use and explain during your project defense.

### Concept 1: Standard C++ (`std::fstream`) vs. OS System Calls (`CreateFileW`)
- In intro C++, you probably used `std::ifstream` and `std::ofstream`. Under the hood, `std::ifstream` eventually calls the OS API anyway, **but** it hides permissions, sharing/locking flags, handle descriptors, and exact OS error codes.
- In this Operating Systems project, calling the **Windows OS API directly**:
  - `CreateFileW(...)` -> opens or creates a file and asks the OS kernel for a **Handle**.
  - `ReadFile(...)` -> reads raw bytes from disk through the OS kernel.
  - `WriteFile(...)` -> writes bytes from your RAM buffer to the OS file system.
  - `CloseHandle(...)` -> returns the handle back to the OS kernel.
- **Defense Tip:** Explain that using Win32 File APIs makes the boundary between **User Mode** (our C++ program) and **Kernel Mode** (Windows NTFS file system driver) explicit!

### Concept 2: What Is a `HANDLE`?
- Think of a `HANDLE` as a **numbered ticket** issued by the Operating System kernel when you open a file.
- Your program cannot touch hard-drive sectors directly (for security!). Instead, it hands the `HANDLE` to `ReadFile()` or `WriteFile()`, and the OS checks whether that handle has `GENERIC_READ` or `GENERIC_WRITE` permission.
- If `CreateFileW` fails, it returns `INVALID_HANDLE_VALUE` (never forget to check for this!).
- If you forget `CloseHandle(hFile)`, you cause a **Resource Leak**, and Windows keeps the file locked so other operations (like Delete or Rename) fail!

### Concept 3: `GetLastError()` and `FormatMessageW()`
- When an OS API fails (returns `FALSE` or `INVALID_HANDLE_VALUE`), Windows stores a numeric error code for the current thread. Calling `GetLastError()` retrieves it immediately:
  - `2` (`ERROR_FILE_NOT_FOUND`): File does not exist.
  - `3` (`ERROR_PATH_NOT_FOUND`): Folder path does not exist.
  - `5` (`ERROR_ACCESS_DENIED`): Permission denied, or file is **Read-Only** (`FILE_ATTRIBUTE_READONLY`).
  - `32` (`ERROR_SHARING_VIOLATION`): File is currently locked by another program!
  - `80` / `183` (`ERROR_FILE_EXISTS` / `ERROR_ALREADY_EXISTS`): A file with that name already exists.
- Passing that error number to `FormatMessageW()` turns the number into a human-readable message from Windows itself!

### Concept 4: File Attributes & Permissions
- `GetFileAttributesW(path)` returns a bitmask of flags (just integers combined with bitwise OR `|`).
- To check if a file is Read-Only:
  ```cpp
  DWORD attrs = GetFileAttributesW(path.c_str());
  bool isReadOnly = (attrs != INVALID_FILE_ATTRIBUTES) && (attrs & FILE_ATTRIBUTE_READONLY);
  ```
- Why use `&` (bitwise AND)? Because `attrs` can contain multiple flags at once (for example, `FILE_ATTRIBUTE_ARCHIVE | FILE_ATTRIBUTE_READONLY`).
- We can also demonstrate toggling Read-Only permission using `SetFileAttributesW`!

### Concept 5: File Locking (`dwShareMode` and `LockFileEx`)
- When calling `CreateFileW`, the 3rd parameter `dwShareMode` tells Windows what *other* processes are allowed to do while you hold the file open:
  - `0` = Exclusive lock (no other process can read, write, or delete this file!).
  - `FILE_SHARE_READ` = Other programs can read the file, **but cannot edit or delete it**.
- Additionally, `LockFileEx` locks a byte range of an open file handle. If another program tries to write to it, Windows returns `ERROR_LOCK_VIOLATION` or `ERROR_SHARING_VIOLATION`.

### Concept 6: Threads, Race Conditions, and Mutexes (Auto-Save)
- **Thread (`std::thread`):** A second worker running inside your program at the same time as the user interface. Our Auto-Save worker sleeps for e.g. 15 seconds, wakes up, checks if the text changed, and saves a recovery copy in the background.
- **Race Condition (Danger!):** What if the user is typing or editing `DocumentState::content` at the *exact* millisecond the Auto-Save thread reads it? Memory can corrupt or crash!
- **Mutex (`std::mutex`):** Think of a mutex as a **single bathroom key**. Whoever holds the key (`std::lock_guard<std::mutex> lock(mtx);`) can read/update `DocumentState` safely. The other thread waits until the key is released automatically when `lock` leaves `{ ... }`.
- **Clean Shutdown:** Never kill a thread abruptly! Set `std::atomic<bool> stopRequested = true`, wake it up via `std::condition_variable::notify_all()`, and call `workerThread.join()` before exiting `main`.

### Concept 7: Unicode on Windows (`std::string` UTF-8 vs. `std::wstring` UTF-16)
- Look at your PDF filename: `مشروع_مقرر_نظم_التشغيل_Operating_System.pdf`. It contains Arabic characters!
- Windows NT/10/11 uses **UTF-16** (`wchar_t` / `std::wstring`) internally for filenames and GUI text, while standard C++ (`std::string`) commonly stores **UTF-8**.
- Therefore:
  - Always use the **`W` (Wide) versions** of Windows APIs (`CreateFileW`, `DeleteFileW`, `GetOpenFileNameW`, `SetWindowTextW`) instead of `A` (ANSI) versions!
  - Use two tiny helper functions in `StringUtils` (`utf8ToWide` and `wideToUtf8` via `MultiByteToWideChar` / `WideCharToMultiByte`) so your editor seamlessly supports **both English and Arabic** filenames and file contents!

### Concept 8: `#include` Headers vs. `std::` Namespace (Why Not `using namespace std;`?)
Beginners often write `#include <iostream>` and `using namespace std;` together, so it is easy to assume `#include <iostream>` replaces `std::`. They actually do completely different jobs:
- **`#include <iostream>`** only imports console input/output tools (`cout`, `cin`, `cerr`). It does **not** import `string` (`<string>`) and does **not** remove `std::`.
- **`std::`** is the **namespace** ("last name") of every standard C++ tool (`std::string`, `std::wstring`, `std::mutex`, `std::thread`).
- **Why we write `std::` explicitly instead of `using namespace std;`:**
  1. **Never pollute `.h` header files:** Any `.cpp` file that includes a header inherits everything inside it. Putting `using namespace std;` in a `.h` file forces that shortcut on the whole project.
  2. **Avoid real C++17 + Windows conflicts:** C++17 defines `std::byte`, while `<windows.h>` also defines `byte`. Using `using namespace std;` alongside `<windows.h>` causes an ambiguity compiler error (`reference to 'byte' is ambiguous`)! Writing `std::wstring` explicitly prevents this completely.

### Concept 9: Why Use `struct`s, `.h` vs `.cpp`, and `const &`?
- **Why `struct`s?** A C++ function can only `return` **one** value. When opening or saving a file, we need 5 pieces of info at once (`success`, `osErrorCode`, `apiName`, `message`, `bytesTransferred`). A `struct` packs related variables into **one clean custom box** so functions can pass and return them cleanly instead of juggling messy global variables.
- **`.h` (Header) vs. `.cpp` (Source):** Think of `.h` as the **restaurant menu** (declares structs and function signatures so other files know what exists) and `.cpp` as the **kitchen** (holds the actual code implementing those functions).
- **`const std::wstring& path`:** `const` guarantees the function will not modify the caller's string, and `&` (pass by reference) avoids copying the whole string in memory.
- **`HANDLE` vs. `HWND`:** A `HANDLE` is a kernel ticket for a system resource like a file or thread; an `HWND` is specifically a **Handle to a Window** (main window, text box, or status bar).

---

## 4. System Architecture & Visual Flowcharts (Start to End)

### 4.1 High-Level 4-Layer System Architecture

```mermaid
flowchart TD
    User["User (Keyboard, Mouse, Menu, Dialogs)"]

    subgraph L1["Layer 1: Presentation / UI Layer (MainWindow)"]
        UI["Win32 Main Window + Menu Bar + EDIT Control"]
        Dlg["Native Dialogs (Open, Save As, File Info, Delete/Rename/Copy/Move, Find/Replace)"]
        Status["Status Bar (Line, Col, Words, Chars, Read-Only Badge, Auto-Save Status)"]
        LogView["Live OS System Call Log Panel"]
    end

    subgraph L2["Layer 2: Application & Concurrency Layer"]
        Doc["DocumentState (Text Buffer, isDirty Flag, File Path, Undo/Redo, Stats, Mutex)"]
        Worker["AutoSaveWorker (Background std::thread + condition_variable)"]
    end

    subgraph L3["Layer 3: Operating System Service Layer"]
        FM["OSFileManager (Create, Open, Read, Write, Delete, Rename, Copy, Move, Metadata, Lock)"]
        Log["OSLogger (Timestamp + API Name + Error Code -> notepad_os.log)"]
    end

    subgraph L4["Layer 4: Windows Operating System Kernel & File System"]
        API["Win32 Kernel APIs (CreateFileW, ReadFile, WriteFile, LockFileEx, GetFileAttributesW, GetLastError)"]
        Clip["Windows Clipboard API (WM_CUT / WM_COPY / WM_PASTE)"]
        Disk["NTFS Storage (User Files + .bak + .autosave + notepad_os.log)"]
    end

    User --> UI
    User --> Dlg
    UI --> Doc
    UI --> Clip
    Dlg --> FM
    Doc <-->|"Thread-Safe Mutex Lock"| Worker
    Worker --> FM
    Doc --> FM
    FM --> Log
    Worker --> Log
    Log --> LogView
    FM --> API
    Log --> API
    API --> Disk
    Doc --> Status
```

---

### 4.2 Master End-to-End Program Lifecycle Flowchart

This shows the complete lifecycle from double-clicking `MiniNotepad.exe` until safe exit.

```mermaid
flowchart TD
    Start(["Program Start: WinMain()"]) --> InitLog["Initialize OSLogger (open notepad_os.log)"]
    InitLog --> LoadCfg["Load recent_files.cfg & Preferences (Font / Theme)"]
    LoadCfg --> InitDoc["Initialize DocumentState (Untitled, Clean, isDirty = false)"]
    InitDoc --> CreateWin["Register & Create MainWindow + EDIT Control + Menu + Status Bar"]
    CreateWin --> StartThread["Start AutoSaveWorker Background Thread (std::thread)"]
    StartThread --> MsgLoop["Enter Win32 Message Loop: GetMessageW() -> DispatchMessageW()"]

    MsgLoop -->|"Event Received"| Action{"Which User Action?"}

    Action -->|"File -> New"| FNew["Run New File Flow"]
    Action -->|"File -> Open / Recent"| FOpen["Run Open File Flow"]
    Action -->|"Text Typed / Selected / Cut / Copy / Paste"| FEdit["Update EDIT & Set isDirty = true & Refresh Stats"]
    Action -->|"File -> Save"| FSave["Run Save File Flow"]
    Action -->|"File -> Save As"| FSaveAs["Run Save As Flow"]
    Action -->|"Manage -> Delete / Rename / Copy / Move"| FManage["Run File Management Flow"]
    Action -->|"Manage -> File Info / Permissions"| FInfo["Run File Info & Read-Only Toggle Flow"]
    Action -->|"Tools -> Find & Replace / Font / Dark Mode"| FTools["Run Bonus Tool Action"]
    Action -->|"File -> Exit or Window X Clicked"| FClose{"Document isDirty == true?"}

    FNew --> MsgLoop
    FOpen --> MsgLoop
    FEdit --> MsgLoop
    FSave --> MsgLoop
    FSaveAs --> MsgLoop
    FManage --> MsgLoop
    FTools --> MsgLoop
    FInfo --> MsgLoop

    FClose -->|"No (Clean)"| Shutdown["Signal AutoSave Thread to Stop"]
    FClose -->|"Yes (Unsaved)"| PromptSave["Show Prompt: Unsaved changes exist. Save before closing?"]
    PromptSave -->|"Yes"| TrySave["Run Save Flow"]
    TrySave -->|"Save Succeeded"| Shutdown
    TrySave -->|"Save Failed or Cancelled"| MsgLoop
    PromptSave -->|"No (Discard)"| Shutdown
    PromptSave -->|"Cancel"| MsgLoop

    Shutdown --> JoinThread["autoSaveWorker.stop() & workerThread.join()"]
    JoinThread --> ReleaseLock["Unlock & Close Any Active File Handle (UnlockFileEx + CloseHandle)"]
    ReleaseLock --> SaveCfg["Save recent_files.cfg & Write Shutdown Entry to OSLogger"]
    SaveCfg --> End(["DestroyWindow -> PostQuitMessage(0) -> Exit Process"])
```

---

### 4.3 Detailed Flow: New File & Open File (With Error & Read-Only Handling)

```mermaid
flowchart TD
    %% NEW FILE SUBFLOW
    NewReq(["Action: New File"]) --> CheckDirtyNew{"isDirty == true?"}
    CheckDirtyNew -->|"No"| ResetDoc["Clear EDIT Control, Reset path='', isDirty=false, isReadOnly=false"]
    CheckDirtyNew -->|"Yes"| AskNew["Prompt: Save changes before creating new file? (Yes/No/Cancel)"]
    AskNew -->|"Cancel"| NewDone(["Abort New File"])
    AskNew -->|"No"| ResetDoc
    AskNew -->|"Yes"| CallSaveNew["Execute Save Flow"]
    CallSaveNew -->|"Success"| ResetDoc
    CallSaveNew -->|"Failed/Cancelled"| NewDone
    ResetDoc --> LogNew["Log OS Event: New Document Created"] --> NewDone

    %% OPEN FILE SUBFLOW
    OpenReq(["Action: Open File"]) --> CheckDirtyOpen{"isDirty == true?"}
    CheckDirtyOpen -->|"Yes"| AskOpen["Prompt: Save current changes first? (Yes/No/Cancel)"]
    AskOpen -->|"Cancel"| OpenAbort(["Abort Open"])
    AskOpen -->|"Yes"| CallSaveOpen["Execute Save Flow"]
    CallSaveOpen -->|"Failed/Cancelled"| OpenAbort
    CallSaveOpen -->|"Success"| ShowOpenDlg["Show GetOpenFileNameW() Dialog"]
    AskOpen -->|"No"| ShowOpenDlg
    CheckDirtyOpen -->|"No"| ShowOpenDlg

    ShowOpenDlg -->|"User Cancelled"| OpenAbort
    ShowOpenDlg -->|"Path Selected"| CheckAttr["OS Call: GetFileAttributesW(path)"]
    CheckAttr -->|"INVALID_FILE_ATTRIBUTES"| OpenErr["Format GetLastError() & Show Error MessageBox"] --> OpenAbort
    CheckAttr -->|"Valid Attributes"| SetROFlag["Check (attrs & FILE_ATTRIBUTE_READONLY)"]
    SetROFlag --> CallCreate["OS Call: CreateFileW(path, GENERIC_READ, FILE_SHARE_READ, OPEN_EXISTING)"]
    CallCreate -->|"INVALID_HANDLE_VALUE"| OpenErr
    CallCreate -->|"Valid HANDLE"| CheckSize["OS Call: GetFileSizeEx(hFile)"]
    CheckSize --> ReadLoop["OS Call: ReadFile(hFile, buffer) until EOF"]
    ReadLoop --> CloseReadH["OS Call: CloseHandle(hFile)"]
    CloseReadH --> LoadUI["Convert UTF-8 -> UTF-16, Put Text in EDIT, Set isDirty=false"]
    LoadUI --> WarnRO{"Is File Read-Only?"}
    WarnRO -->|"Yes"| ShowROBadge["Set Read-Only Status Badge & Notify User (Read-Only Mode)"]
    WarnRO -->|"No"| TryLock["Optional: Acquire Shared Read Lock / Update Recent Files"]
    ShowROBadge --> LogOpen["OSLogger: Record Open + Bytes Read + Handle"]
    TryLock --> LogOpen
    LogOpen --> OpenDone(["Open Complete"])
```

---

### 4.4 Detailed Flow: Save & Save As (Permissions, `.txt` Validation, & Backup)

```mermaid
flowchart TD
    SaveReq(["Action: Save File"]) --> HasPath{"Does Document Have a File Path?"}
    HasPath -->|"No (Untitled)"| SaveAsReq(["Action: Save As"])
    HasPath -->|"Yes"| CheckRO{"Is File Read-Only?"}

    CheckRO -->|"Yes"| AskRO["Warn User: File is Read-Only! Offer 'Save As New File' or Cancel"]
    AskRO -->|"Save As"| SaveAsReq
    AskRO -->|"Cancel"| SaveEnd(["Save Cancelled"])

    SaveAsReq --> ShowSaveDlg["Show GetSaveFileNameW() Dialog"]
    ShowSaveDlg -->|"User Cancelled"| SaveEnd
    ShowSaveDlg -->|"Path Chosen"| CheckExt{"Does Path End With .txt or Valid Extension?"}
    CheckExt -->|"No Extension"| AppendTxt["Append '.txt' Automatically"] --> WriteStart
    CheckExt -->|"Has Extension"| WriteStart

    CheckRO -->|"No"| BackupCheck{"Backup Enabled & File Exists?"}
    BackupCheck -->|"Yes"| MakeBak["OS Call: CopyFileW(path, path + '.bak', FALSE)"] --> WriteStart
    BackupCheck -->|"No"| WriteStart

    WriteStart["Convert EDIT Text UTF-16 -> UTF-8 Bytes"] --> OpenWrite["OS Call: CreateFileW(path, GENERIC_WRITE, 0, CREATE_ALWAYS)"]
    OpenWrite -->|"INVALID_HANDLE_VALUE"| SaveFail["GetLastError() (e.g., ERROR_ACCESS_DENIED=5 or SHARING_VIOLATION=32)"]
    SaveFail --> ShowSaveErr["Show Descriptive OS Error MessageBox & Log Failure"] --> SaveEnd

    OpenWrite -->|"Valid HANDLE"| DoWrite["OS Call: WriteFile(hFile, bytes, size, &bytesWritten)"]
    DoWrite -->|"FALSE or bytesWritten != size"| CloseFail["CloseHandle(hFile)"] --> SaveFail
    DoWrite -->|"Success"| FlushDisk["OS Call: FlushFileBuffers(hFile) -> CloseHandle(hFile)"]
    FlushDisk --> UpdateState["Set isDirty = false, Update Path, Title, Stats, LastModified"]
    UpdateState --> DelAutoSave["Delete Temporary .autosave Recovery File if Present"]
    DelAutoSave --> LogSave["OSLogger: Record Save Success + Bytes Written"]
    LogSave --> NotifyOK["Update Status Bar: 'Saved Successfully'"] --> SaveEnd
```

---

### 4.5 Detailed Flow: File Management Operations (Delete, Rename, Copy, Move)

```mermaid
flowchart TD
    MgmtStart(["User Selects File Management Action"]) --> PickOp{"Which Operation?"}

    %% DELETE FLOW
    PickOp -->|"Delete File"| PickDel["Select Target File via GetOpenFileNameW"]
    PickDel --> ConfirmDel["Show Confirmation: Permanently delete filename? (Yes/No)"]
    ConfirmDel -->|"No"| MgmtEnd(["Operation Cancelled"])
    ConfirmDel -->|"Yes"| CheckOpenDel{"Is This the Currently Open File?"}
    CheckOpenDel -->|"Yes"| ReleaseHDel["Release File Lock / Handle First"] --> CallDel
    CheckOpenDel -->|"No"| CallDel["OS Call: DeleteFileW(targetPath)"]
    CallDel -->|"TRUE"| ResetIfOpen["If it was open -> Reset Editor to Untitled"] --> LogMgmt["Log Success to OSLogger"] --> MgmtEnd
    CallDel -->|"FALSE"| HandleErr["Read GetLastError() (Access Denied / Sharing Violation) -> Show Error & Log"] --> MgmtEnd

    %% RENAME FLOW
    PickOp -->|"Rename File"| PickRen["Select Existing File + Prompt New Filename"]
    PickRen --> BuildNewPath["Combine Original Folder + New Filename"]
    BuildNewPath --> CheckDup["OS Call: GetFileAttributesW(newPath)"]
    CheckDup -->|"!= INVALID_FILE_ATTRIBUTES (Exists!)"| DupErr["Show Error: A file with this name already exists!"] --> MgmtEnd
    CheckDup -->|"Does Not Exist"| CallRen["OS Call: MoveFileExW(oldPath, newPath, 0)"]
    CallRen -->|"FALSE"| HandleErr
    CallRen -->|"TRUE"| UpdateOpenPath["If Open File -> Update DocumentState.filePath & Window Title"] --> LogMgmt

    %% COPY FLOW
    PickOp -->|"Copy File"| PickCopy["Select Source File + Destination Path"]
    PickCopy --> CheckCopyExist{"Destination Already Exists?"}
    CheckCopyExist -->|"Yes"| AskOverwriteCopy["Confirm Overwrite? (Yes/No)"]
    AskOverwriteCopy -->|"No"| MgmtEnd
    AskOverwriteCopy -->|"Yes"| CallCopyOverwrite["OS Call: CopyFileW(src, dst, FALSE)"]
    CheckCopyExist -->|"No"| CallCopySafe["OS Call: CopyFileW(src, dst, TRUE)"]
    CallCopyOverwrite -->|"TRUE"| LogMgmt
    CallCopyOverwrite -->|"FALSE"| HandleErr
    CallCopySafe -->|"TRUE"| LogMgmt
    CallCopySafe -->|"FALSE"| HandleErr

    %% MOVE FLOW
    PickOp -->|"Move File"| PickMove["Select Source File + Destination Folder/Path"]
    PickMove --> CheckMoveExist{"Destination Already Exists?"}
    CheckMoveExist -->|"Yes"| AskOverwriteMove["Confirm Overwrite? (Yes/No)"]
    AskOverwriteMove -->|"No"| MgmtEnd
    AskOverwriteMove -->|"Yes"| CallMoveOver["OS Call: MoveFileExW(src, dst, MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING)"]
    CheckMoveExist -->|"No"| CallMoveSafe["OS Call: MoveFileExW(src, dst, MOVEFILE_COPY_ALLOWED)"]
    CallMoveOver -->|"TRUE"| UpdateMovedOpen["If Open File -> Update DocumentState.filePath"] --> LogMgmt
    CallMoveOver -->|"FALSE"| HandleErr
    CallMoveSafe -->|"TRUE"| UpdateMovedOpen
    CallMoveSafe -->|"FALSE"| HandleErr
```

---

### 4.6 Background Auto-Save Thread & Mutex Synchronization Flow

This flowchart proves how we safely apply **OS Concurrency & Synchronization** without race conditions or frozen UI.

```mermaid
flowchart TD
    Init(["Main Thread Launches AutoSaveWorker"]) --> Spawn["Create std::thread running AutoSaveLoop()"]
    Spawn --> LoopStart{"Is stopRequested == true?"}

    LoopStart -->|"Yes"| ThreadExit(["Exit Thread Cleanly"])
    LoopStart -->|"No"| SleepWait["Wait on condition_variable for 15 seconds (or wake early on stop)"]

    SleepWait --> CheckStopAfterWake{"Is stopRequested == true?"}
    CheckStopAfterWake -->|"Yes"| ThreadExit
    CheckStopAfterWake -->|"No"| LockDoc["Lock DocumentState::mtx (std::lock_guard)"]

    LockDoc --> CheckNeed{"Is autoSaveEnabled AND isDirty AND text changed since last autosave?"}
    CheckNeed -->|"No"| UnlockSkip["Unlock Mutex"] --> LoopStart
    CheckNeed -->|"Yes"| CopySnapshot["Copy text buffer & filePath into local thread variables"]
    CopySnapshot --> UnlockDo["Unlock Mutex Immediately (Main UI Never Blocked!)"]

    UnlockDo --> ChooseTarget{"Has Valid Writable Path?"}
    ChooseTarget -->|"No (Untitled or Read-Only)"| RecoveryPath["Target = AppFolder / autosave_untitled.tmp"]
    ChooseTarget -->|"Yes"| SidecarPath["Target = originalPath + '.autosave'"]

    RecoveryPath --> WriteAuto["OS Call: CreateFileW + WriteFile + CloseHandle"]
    SidecarPath --> WriteAuto
    WriteAuto --> LogAuto["OSLogger (Mutex Protected): Log AutoSave Thread TID + Bytes Written"]
    LogAuto --> NotifyUI["PostMessageW(hMainWnd, WM_APP_AUTOSAVE_DONE) to update Status Bar safely"]
    NotifyUI --> LoopStart
```

> **Why write to `.autosave` instead of silently overwriting the user's real `.txt` file?**
> Think like a systems engineer! If a user accidentally deletes half a document and hasn't pressed Ctrl+S yet, blindly overwriting their original `.txt` file would destroy their work. Writing to a `.autosave` recovery file (and cleaning it up when the user explicitly clicks Save) protects user data while still demonstrating background file I/O, mutexes, and recovery! (And you can also offer an optional setting toggle: *"Auto-Save Recovery Copy"* vs *"Direct Auto-Save to Open File"*.)

---

### 4.7 Document State Transition Diagram

```mermaid
stateDiagram-v2
    [*] --> UntitledClean : App Start / New File

    UntitledClean --> UntitledDirty : User types / edits / pastes text
    UntitledDirty --> UntitledClean : User discards changes on New
    UntitledDirty --> FileClean : Save As succeeds

    UntitledClean --> FileClean : Open File (Writable)
    UntitledClean --> FileReadOnly : Open File (READONLY attribute)

    FileClean --> FileDirty : User types / edits / pastes text
    FileDirty --> FileClean : Save succeeds (isDirty = false)
    FileDirty --> FileClean : Save As to new file succeeds
    FileDirty --> UntitledClean : User discards & clicks New

    FileReadOnly --> FileDirty : User edits buffer in memory
    FileReadOnly --> FileClean : User removes Read-Only flag in Properties
    FileDirty --> FileClean : Save As to new writable file

    FileClean --> [*] : Safe Exit
    FileReadOnly --> [*] : Safe Exit
    FileDirty --> [*] : Save or Discard confirmed -> Safe Exit
```

---

### 4.8 Sequence Diagram: Inside a Single "Save File" OS Trace

This diagram is awesome to include in your final PDF report (Section 9 & 11) and presentation!

```mermaid
sequenceDiagram
    participant U as User
    participant GUI as MainWindow (UI Thread)
    participant Doc as DocumentState (Mutex)
    participant FM as OSFileManager
    participant OS as Windows Kernel (NTFS)
    participant Log as OSLogger

    U->>GUI: Clicks File -> Save (Ctrl+S)
    GUI->>GUI: Read text from EDIT control (GetWindowTextW)
    GUI->>Doc: Lock mutex & update buffer snapshot
    Doc-->>GUI: Snapshot ready + target path
    GUI->>FM: writeTextFile(path, utf8Content)
    FM->>OS: GetFileAttributesW(path)
    OS-->>FM: Attributes (check FILE_ATTRIBUTE_READONLY)
    alt File is Read-Only
        FM->>Log: Log WARN (FILE_ATTRIBUTE_READONLY blocked write)
        FM-->>GUI: OperationResult(false, ERROR_ACCESS_DENIED)
        GUI-->>U: MessageBox: File is Read-Only! Use Save As?
    else File is Writable
        FM->>OS: CreateFileW(path, GENERIC_WRITE, 0, CREATE_ALWAYS)
        OS-->>FM: HANDLE hFile
        FM->>OS: WriteFile(hFile, buffer, byteCount, &written)
        OS-->>FM: TRUE (written == byteCount)
        FM->>OS: FlushFileBuffers(hFile)
        FM->>OS: CloseHandle(hFile)
        FM->>Log: Log INFO (WriteFile OK, bytes written, HANDLE closed)
        FM-->>GUI: OperationResult(true, "Saved successfully")
        GUI->>Doc: Set isDirty = false
        GUI-->>U: Update Title & Status Bar ("Saved")
    end
```

---

## 5. Project Folder Structure & File Responsibilities

Keep your codebase organized cleanly into `include/`, `src/`, `tests/`, and `docs/`. Each file is small, readable, and has one clear job:

```text
C:\Users\User\Desktop\notepad\
├── مشروع_مقرر_نظم_التشغيل_Operating_System.pdf   # Official course specification
├── PROJECT_PLAN.md                                 # This complete blueprint
├── build.bat                                       # One-click g++ build script for Windows
├── include/
│   ├── Types.h             # Core structs: OperationResult, FileMetadata, TextStats, LogEntry
│   ├── StringUtils.h       # UTF-8 <-> UTF-16 helpers, path helpers, .txt extension helper
│   ├── OSLogger.h          # Thread-safe file logger + live UI callback hook
│   ├── OSFileManager.h     # Pure Win32 OS File, Permission, Lock, & Metadata wrapper
│   ├── DocumentState.h     # Thread-safe document model (path, text, dirty flag, find/replace, stats)
│   ├── AutoSaveWorker.h    # Background std::thread auto-save loop with mutex & condition_variable
│   └── MainWindow.h        # Native Win32 GUI window, menus, dialogs, status bar, log pane
├── src/
│   ├── StringUtils.cpp
│   ├── OSLogger.cpp
│   ├── OSFileManager.cpp
│   ├── DocumentState.cpp
│   ├── AutoSaveWorker.cpp
│   ├── MainWindow.cpp
│   └── main.cpp            # WinMain entry point
├── tests/
│   └── test_os_engine.cpp  # Console test program to verify Phases 1-4 before building GUI
├── build/                  # Compiled executables (.exe) and runtime log/config files
└── docs/                   # Diagrams, screenshots, PDF report, and presentation slides
```

---

## 6. Detailed Module, Struct, & Function Blueprint

### 6.1 `include/Types.h` — Shared Data Types

```cpp
#pragma once
#include <string>
#include <cstdint>
#include <cstddef>
#include <windows.h>

struct OperationResult {
    bool success = false;
    DWORD osErrorCode = 0;       // From GetLastError()
    std::wstring apiName;        // e.g., L"CreateFileW", L"DeleteFileW"
    std::wstring message;        // Human-readable result or OS error message
    DWORD bytesTransferred = 0;  // Bytes read or written
};

struct FileMetadata {
    bool exists = false;
    std::wstring fileName;       // e.g., L"notes.txt"
    std::wstring fullPath;       // e.g., L"C:\\Users\\User\\Desktop\\notes.txt"
    std::wstring extension;      // e.g., L".txt"
    uint64_t sizeBytes = 0;      // From GetFileSizeEx()
    std::wstring lastModified;   // Formatted local date/time from GetFileTime()
    bool isReadOnly = false;     // (attrs & FILE_ATTRIBUTE_READONLY) != 0
    bool isHidden = false;       // (attrs & FILE_ATTRIBUTE_HIDDEN) != 0
    bool isDirectory = false;    // (attrs & FILE_ATTRIBUTE_DIRECTORY) != 0
    DWORD rawAttributes = 0;     // Raw bitmask from GetFileAttributesW()
};

struct TextStats {
    size_t characters = 0;
    size_t words = 0;
    size_t lines = 1;
    size_t currentLine = 1;
    size_t currentColumn = 1;
};

struct LogEntry {
    std::wstring timestamp;      // HH:MM:SS.mmm
    DWORD threadId = 0;          // GetCurrentThreadId()
    std::wstring level;          // INFO, WARN, ERROR
    std::wstring apiCall;        // e.g., L"CreateFileW"
    std::wstring details;        // File path, byte count, error code
};
```

#### Line-by-Line Explanation of `Types.h`

- **Header Lines:**
  - `#pragma once` — Tells the compiler not to load this file twice in the same `.cpp` translation unit (prevents *"redefinition of struct"* errors).
  - `#include <string>` — Gives us `std::string` (UTF-8 bytes) and `std::wstring` (UTF-16 wide text). Note: `<iostream>` is **not** included here because `Types.h` only defines data structures and does not print to a console.
  - `#include <cstdint>` — Gives us fixed-width integers like `uint64_t`.
  - `#include <cstddef>` — Gives us `size_t` (unsigned count/size type).
  - `#include <windows.h>` — Imports Windows OS types (`DWORD`, `HANDLE`, `BOOL`) and Win32 APIs.
- **`struct OperationResult` (The report card returned by every file function):**
  - `bool success = false;` — Whether the OS call worked. `= false` is a safe default so uninitialized variables don't hold garbage memory.
  - `DWORD osErrorCode = 0;` — `DWORD` ("Double Word") is a Windows 32-bit unsigned integer (`0` = `ERROR_SUCCESS`). Stores `GetLastError()` on failure.
  - `std::wstring apiName;` — Wide string holding the Win32 function called (e.g., `L"CreateFileW"`). The `L` prefix creates a wide `wchar_t` literal. Starts empty automatically.
  - `std::wstring message;` — Human-readable result or formatted Windows error message ready for `MessageBoxW`.
  - `DWORD bytesTransferred = 0;` — Byte count read by `ReadFile` or written by `WriteFile`.
  - `};` — Every C++ `struct` definition ends with a semicolon.
- **`struct FileMetadata` (Powers Requirement #10: File Properties):**
  - `bool exists = false;` — True only if the file was found on disk.
  - `fileName`, `fullPath`, `extension` — Notice `C:\\Users...` in the comment uses `\\` because a single `\` in C++ strings starts an escape sequence (like `\n`).
  - `uint64_t sizeBytes = 0;` — Unsigned 64-bit integer so files larger than 4 GB don't overflow (matches `LARGE_INTEGER` from `GetFileSizeEx`).
  - `std::wstring lastModified;` — Local formatted timestamp converted from `GetFileTime()`.
  - `isReadOnly`, `isHidden`, `isDirectory`, `rawAttributes` — `GetFileAttributesW()` packs multiple Yes/No flags into individual bits of one `DWORD` (`rawAttributes`). Bitwise AND (`(attrs & FILE_ATTRIBUTE_READONLY) != 0`) extracts each permission/flag cleanly.
- **`struct TextStats` (Powers the live Status Bar):**
  - Uses `size_t` (standard unsigned type for counts).
  - `lines`, `currentLine`, and `currentColumn` default to `1` (not `0`) because even an empty Notepad document starts at `Ln 1, Col 1`.
- **`struct LogEntry` (Powers `notepad_os.log` & Live OS Activity Panel):**
  - `timestamp` — Time of the OS call.
  - `threadId` — `DWORD` from `GetCurrentThreadId()`. Proves visually that the Auto-Save background thread runs on a different Thread ID than the Main UI thread!
  - `level`, `apiCall`, `details` — Severity (`INFO`/`WARN`/`ERROR`), Win32 API name, and operation details (path, bytes, error code).

#### How These Structs Are Used in Practice

```cpp
// Example 1: Inside OSFileManager.cpp — filling and returning OperationResult
OperationResult OSFileManager::deleteFile(const std::wstring& path) {
    OperationResult res;
    res.apiName = L"DeleteFileW";

    // .c_str() converts std::wstring into the raw const wchar_t* pointer Windows expects
    if (!DeleteFileW(path.c_str())) {
        res.success = false;
        res.osErrorCode = GetLastError();
        res.message = StringUtils::formatWindowsError(res.osErrorCode);
        logger.log(L"ERROR", res.apiName, path + L" -> " + res.message);
        return res; // Returns all 5 fields cleanly inside one struct!
    }

    res.success = true;
    res.message = L"File deleted successfully.";
    logger.log(L"INFO", res.apiName, L"Deleted: " + path);
    return res;
}

// Example 2: Inside MainWindow.cpp — reading the returned struct
OperationResult res = fileManager.deleteFile(selectedPath);
if (!res.success) {
    MessageBoxW(hMainWnd, res.message.c_str(), res.apiName.c_str(), MB_OK | MB_ICONERROR);
}
```

---

### 6.2 `include/StringUtils.h` & `src/StringUtils.cpp` — Encoding & Path Helpers

#### Code: `include/StringUtils.h`

```cpp
#pragma once
#include <string>
#include <windows.h>

namespace StringUtils {

std::wstring utf8ToWide(const std::string& utf8);
std::string wideToUtf8(const std::wstring& wide);

std::wstring ensureTxtExtension(const std::wstring& path);
std::wstring getDirectoryPart(const std::wstring& fullPath);
std::wstring getFileNamePart(const std::wstring& fullPath);
std::wstring getExtensionPart(const std::wstring& fullPath);

std::wstring formatWindowsError(DWORD errorCode);
std::wstring normalizeToCRLF(const std::wstring& text);
std::wstring trim(const std::wstring& s);
std::wstring getExecutableDirectory();

} // namespace StringUtils
```

#### Line-by-Line Explanation of `include/StringUtils.h`

- `#pragma once` — Ensures this header is processed only once per `.cpp` file.
- `#include <string>` & `#include <windows.h>` — Needed for `std::string`, `std::wstring`, and `DWORD`.
- `namespace StringUtils { ... }` — Groups all utility functions under the name `StringUtils::` (so in `OSFileManager.cpp` we call `StringUtils::formatWindowsError(...)` cleanly without name collisions).
- `utf8ToWide` & `wideToUtf8` — Convert between UTF-8 (`std::string`, used on disk) and UTF-16 (`std::wstring`, used by Windows `W` APIs and the GUI).
- `ensureTxtExtension` — Appends `.txt` if the user typed a filename with no extension (PDF Requirement #5).
- `getDirectoryPart`, `getFileNamePart`, `getExtensionPart` — Split a full path like `C:\Docs\notes.txt` into folder (`C:\Docs`), filename (`notes.txt`), and extension (`.txt`).
- `formatWindowsError` — Translates numeric OS error codes from `GetLastError()` into human-readable sentences.
- `normalizeToCRLF` — Converts Linux/LF line endings (`\n`) to Windows `EDIT` control line endings (`\r\n`) so loaded files never lose line breaks.
- `trim` & `getExecutableDirectory` — Strip extra whitespace and locate the folder containing `MiniNotepad.exe` (so logs and config stay beside the app).

#### Code: `src/StringUtils.cpp`

```cpp
#include "StringUtils.h"
#include <cwctype>

namespace StringUtils {

std::wstring utf8ToWide(const std::string& utf8) {
    if (utf8.empty()) {
        return L"";
    }
    int needed = MultiByteToWideChar(
        CP_UTF8, 0, utf8.c_str(), static_cast<int>(utf8.size()), nullptr, 0);
    if (needed <= 0) {
        return L"";
    }
    std::wstring result(static_cast<size_t>(needed), L'\0');
    MultiByteToWideChar(
        CP_UTF8, 0, utf8.c_str(), static_cast<int>(utf8.size()), &result[0], needed);
    return result;
}

std::string wideToUtf8(const std::wstring& wide) {
    if (wide.empty()) {
        return "";
    }
    int needed = WideCharToMultiByte(
        CP_UTF8, 0, wide.c_str(), static_cast<int>(wide.size()),
        nullptr, 0, nullptr, nullptr);
    if (needed <= 0) {
        return "";
    }
    std::string result(static_cast<size_t>(needed), '\0');
    WideCharToMultiByte(
        CP_UTF8, 0, wide.c_str(), static_cast<int>(wide.size()),
        &result[0], needed, nullptr, nullptr);
    return result;
}

std::wstring getDirectoryPart(const std::wstring& fullPath) {
    size_t pos = fullPath.find_last_of(L"\\/");
    if (pos == std::wstring::npos) {
        return L"";
    }
    return fullPath.substr(0, pos);
}

std::wstring getFileNamePart(const std::wstring& fullPath) {
    size_t pos = fullPath.find_last_of(L"\\/");
    if (pos == std::wstring::npos) {
        return fullPath;
    }
    return fullPath.substr(pos + 1);
}

std::wstring getExtensionPart(const std::wstring& fullPath) {
    std::wstring fileName = getFileNamePart(fullPath);
    size_t dotPos = fileName.find_last_of(L'.');
    if (dotPos == std::wstring::npos || dotPos == 0) {
        return L"";
    }
    return fileName.substr(dotPos);
}

std::wstring ensureTxtExtension(const std::wstring& path) {
    std::wstring trimmed = trim(path);
    if (trimmed.empty()) {
        return L"";
    }
    std::wstring fileName = getFileNamePart(trimmed);
    size_t dotPos = fileName.find_last_of(L'.');
    if (dotPos == std::wstring::npos) {
        return trimmed + L".txt";
    }
    if (dotPos == fileName.size() - 1) {
        return trimmed + L"txt";
    }
    return trimmed;
}

std::wstring formatWindowsError(DWORD errorCode) {
    LPWSTR rawBuffer = nullptr;
    DWORD flags = FORMAT_MESSAGE_ALLOCATE_BUFFER |
                  FORMAT_MESSAGE_FROM_SYSTEM |
                  FORMAT_MESSAGE_IGNORE_INSERTS;

    DWORD length = FormatMessageW(
        flags,
        nullptr,
        errorCode,
        MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
        reinterpret_cast<LPWSTR>(&rawBuffer),
        0,
        nullptr);

    std::wstring message;
    if (length > 0 && rawBuffer != nullptr) {
        message.assign(rawBuffer, length);
        while (!message.empty() &&
               (message.back() == L'\r' || message.back() == L'\n' || message.back() == L' ')) {
            message.pop_back();
        }
        LocalFree(rawBuffer);
    } else {
        message = L"Unknown Windows system error";
    }

    return message + L" (Error Code: " + std::to_wstring(errorCode) + L")";
}

std::wstring normalizeToCRLF(const std::wstring& text) {
    std::wstring out;
    out.reserve(text.size() + 32);
    for (size_t i = 0; i < text.size(); ++i) {
        if (text[i] == L'\r') {
            out.push_back(L'\r');
            if (i + 1 < text.size() && text[i + 1] == L'\n') {
                out.push_back(L'\n');
                ++i;
            } else {
                out.push_back(L'\n');
            }
        } else if (text[i] == L'\n') {
            out.push_back(L'\r');
            out.push_back(L'\n');
        } else {
            out.push_back(text[i]);
        }
    }
    return out;
}

std::wstring trim(const std::wstring& s) {
    size_t start = 0;
    while (start < s.size() && std::iswspace(static_cast<wint_t>(s[start]))) {
        ++start;
    }
    size_t end = s.size();
    while (end > start && std::iswspace(static_cast<wint_t>(s[end - 1]))) {
        --end;
    }
    return s.substr(start, end - start);
}

std::wstring getExecutableDirectory() {
    wchar_t buffer[MAX_PATH] = {};
    DWORD len = GetModuleFileNameW(nullptr, buffer, MAX_PATH);
    if (len == 0) {
        return L".";
    }
    std::wstring dir = getDirectoryPart(std::wstring(buffer, len));
    return dir.empty() ? L"." : dir;
}

} // namespace StringUtils
```

#### Line-by-Line Explanation of `src/StringUtils.cpp`

- `utf8ToWide` & `wideToUtf8`:
  - First `if (empty())` avoids passing length `0` to Windows conversion APIs (which treat `0` as an error).
  - Step 1 calls `MultiByteToWideChar` with `nullptr, 0` to **ask Windows how many characters are needed**.
  - Step 2 creates a string of that exact size (`std::wstring result(needed, L'\0')`) and calls the function a second time passing `&result[0]` to fill the characters.
- `getDirectoryPart` & `getFileNamePart`:
  - `find_last_of(L"\\/")` searches backwards for either backslash `\` or forward slash `/`.
  - `std::wstring::npos` means "not found".
- `getExtensionPart`:
  - Searches for `.` **inside `fileName` only** (not the whole path!) so a folder like `C:\my.folder\notes` is never tricked into thinking `.folder` is the file extension.
- `ensureTxtExtension`:
  - If there is no `.` in the filename, appends `L".txt"`. If the user ended with a trailing dot (`notes.`), appends `L"txt"`. Otherwise keeps the user's extension (e.g., `.txt`, `.log`, `.md`).
- `formatWindowsError`:
  - `FORMAT_MESSAGE_ALLOCATE_BUFFER` asks Windows to allocate the error message string itself into `rawBuffer`.
  - We copy it into `std::wstring`, strip trailing `\r\n`, and **must** call `LocalFree(rawBuffer)` so we don't leak memory.
  - Appends `(Error Code: N)` so you can show the exact Windows error code during your defense!
- `normalizeToCRLF`:
  - Standard Win32 `EDIT` controls require `\r\n` for new lines. If you open a `.txt` file created with Unix `\n` line endings, this converts lone `\n` or `\r` into `\r\n`.
- `trim` & `getExecutableDirectory`:
  - `std::iswspace` checks spaces/tabs/newlines safely; `GetModuleFileNameW(nullptr, ...)` asks Windows for the full path of our running `.exe` so we can extract its folder.

---

### 6.3 `include/OSLogger.h` & `src/OSLogger.cpp` — Thread-Safe Logger & Live UI Observer

#### Code: `include/OSLogger.h`

```cpp
#pragma once
#include "Types.h"
#include <mutex>
#include <vector>

class OSLogger {
public:
    OSLogger() = default;
    ~OSLogger();

    bool initialize(const std::wstring& logFilePath);
    void setUiNotifyWindow(HWND hwnd, UINT messageId);

    void log(const std::wstring& level,
             const std::wstring& apiCall,
             const std::wstring& details);

    std::vector<LogEntry> consumePendingUiEntries();
    std::wstring getLogFilePath() const;
    void close();

    static std::wstring formatEntryLine(const LogEntry& entry);

private:
    HANDLE hLogFile = INVALID_HANDLE_VALUE;
    std::wstring filePath;
    mutable std::mutex logMutex;
    HWND notifyHwnd = nullptr;
    UINT notifyMsg = 0;
    std::vector<LogEntry> pendingUiEntries;
};
```

#### Line-by-Line Explanation of `include/OSLogger.h`

- `#include <mutex>` & `#include <vector>` — Give us `std::mutex` (thread safety lock) and `std::vector` (dynamic list of pending log lines for the GUI).
- `OSLogger() = default; ~OSLogger();` — Default constructor, plus a destructor (`~OSLogger`) that automatically calls `close()` when the program ends so the log file handle is never leaked.
- `initialize(logFilePath)` — Opens `notepad_os.log` on disk with `CreateFileW`.
- `setUiNotifyWindow(hwnd, messageId)` — Registers the main window handle so `OSLogger` can send a safe wake-up message (`PostMessageW`) whenever a new log line arrives.
- `log(level, apiCall, details)` — Thread-safe logging method called from both the Main UI thread and the Background Auto-Save thread.
- `consumePendingUiEntries()` — Lets the UI thread safely collect and clear queued log lines without holding pointers across threads.
- `mutable std::mutex logMutex` — `mutable` lets even `const` methods (like `getLogFilePath()`) lock the mutex cleanly.

#### Code: `src/OSLogger.cpp`

```cpp
#include "OSLogger.h"
#include "StringUtils.h"
#include <iomanip>
#include <sstream>

OSLogger::~OSLogger() {
    close();
}

bool OSLogger::initialize(const std::wstring& logFilePath) {
    std::lock_guard<std::mutex> lock(logMutex);
    if (hLogFile != INVALID_HANDLE_VALUE) {
        CloseHandle(hLogFile);
        hLogFile = INVALID_HANDLE_VALUE;
    }

    filePath = logFilePath;
    hLogFile = CreateFileW(
        filePath.c_str(),
        GENERIC_WRITE,
        FILE_SHARE_READ,
        nullptr,
        OPEN_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,
        nullptr);

    if (hLogFile == INVALID_HANDLE_VALUE) {
        return false;
    }

    LARGE_INTEGER zero{};
    SetFilePointerEx(hLogFile, zero, nullptr, FILE_END);
    return true;
}

void OSLogger::setUiNotifyWindow(HWND hwnd, UINT messageId) {
    std::lock_guard<std::mutex> lock(logMutex);
    notifyHwnd = hwnd;
    notifyMsg = messageId;
}

void OSLogger::log(const std::wstring& level,
                   const std::wstring& apiCall,
                   const std::wstring& details) {
    SYSTEMTIME st{};
    GetLocalTime(&st);

    std::wostringstream ts;
    ts << std::setw(4) << std::setfill(L'0') << st.wYear << L'-'
       << std::setw(2) << std::setfill(L'0') << st.wMonth << L'-'
       << std::setw(2) << std::setfill(L'0') << st.wDay << L' '
       << std::setw(2) << std::setfill(L'0') << st.wHour << L':'
       << std::setw(2) << std::setfill(L'0') << st.wMinute << L':'
       << std::setw(2) << std::setfill(L'0') << st.wSecond << L'.'
       << std::setw(3) << std::setfill(L'0') << st.wMilliseconds;

    LogEntry entry;
    entry.timestamp = ts.str();
    entry.threadId = GetCurrentThreadId();
    entry.level = level;
    entry.apiCall = apiCall;
    entry.details = details;

    std::string utf8Line = StringUtils::wideToUtf8(formatEntryLine(entry) + L"\r\n");

    HWND targetWnd = nullptr;
    UINT targetMsg = 0;

    {
        std::lock_guard<std::mutex> lock(logMutex);
        if (hLogFile != INVALID_HANDLE_VALUE && !utf8Line.empty()) {
            DWORD written = 0;
            WriteFile(hLogFile, utf8Line.data(),
                      static_cast<DWORD>(utf8Line.size()), &written, nullptr);
        }

        if (pendingUiEntries.size() < 500) {
            pendingUiEntries.push_back(entry);
        }
        targetWnd = notifyHwnd;
        targetMsg = notifyMsg;
    }

    if (targetWnd != nullptr && targetMsg != 0) {
        PostMessageW(targetWnd, targetMsg, 0, 0);
    }
}

std::vector<LogEntry> OSLogger::consumePendingUiEntries() {
    std::lock_guard<std::mutex> lock(logMutex);
    std::vector<LogEntry> out;
    out.swap(pendingUiEntries);
    return out;
}

std::wstring OSLogger::getLogFilePath() const {
    std::lock_guard<std::mutex> lock(logMutex);
    return filePath;
}

void OSLogger::close() {
    std::lock_guard<std::mutex> lock(logMutex);
    if (hLogFile != INVALID_HANDLE_VALUE) {
        CloseHandle(hLogFile);
        hLogFile = INVALID_HANDLE_VALUE;
    }
}

std::wstring OSLogger::formatEntryLine(const LogEntry& entry) {
    std::wostringstream oss;
    oss << L"[" << entry.timestamp << L"] "
        << L"[TID:" << entry.threadId << L"] "
        << L"[" << entry.level << L"] "
        << entry.apiCall << L" | " << entry.details;
    return oss.str();
}
```

#### Line-by-Line Explanation of `src/OSLogger.cpp`

- `initialize`:
  - Calls `CreateFileW(..., GENERIC_WRITE, FILE_SHARE_READ, nullptr, OPEN_ALWAYS, ...)` — `OPEN_ALWAYS` opens the existing log file or creates a brand-new one if missing, while `FILE_SHARE_READ` lets you view `notepad_os.log` while the editor is running!
  - `SetFilePointerEx(hLogFile, zero, nullptr, FILE_END)` jumps to the **end** of the file so new log entries append instead of erasing older logs.
- `log`:
  - `GetLocalTime(&st)` fills a `SYSTEMTIME` struct with year, month, day, hour, minute, second, and milliseconds.
  - `std::wostringstream` + `std::setw` / `std::setfill` pads numbers like `9` into `09`.
  - `GetCurrentThreadId()` records which thread performed the OS call (Main UI vs. Auto-Save).
  - `{ std::lock_guard<std::mutex> lock(logMutex); ... }` wraps ONLY the file write and vector push inside `{ ... }` so the mutex is unlocked **before** calling `PostMessageW` (good concurrency hygiene!).
  - `PostMessageW` posts a message asynchronously to the GUI thread's message queue — never touching Win32 GUI controls directly from a background thread.
- `consumePendingUiEntries`:
  - `out.swap(pendingUiEntries)` moves all waiting entries out and leaves `pendingUiEntries` empty in `O(1)` time.

---

### 6.4 `include/OSFileManager.h` & `src/OSFileManager.cpp` — Core Windows OS Interface

Every function returns `OperationResult` (or fills `FileMetadata`) and logs its exact Win32 API calls to `OSLogger`.

| Method | Exact Win32 OS APIs Called | Purpose & Edge Cases Handled |
|---|---|---|
| `readTextFile(path, outUtf8, outIsReadOnly)` | `GetFileAttributesW`, `CreateFileW(GENERIC_READ)`, `GetFileSizeEx`, `ReadFile`, `CloseHandle` | Checks existence; detects Read-Only; handles files in read loop; strips optional UTF-8 BOM; reports `ERROR_FILE_NOT_FOUND`, `ERROR_ACCESS_DENIED`, `ERROR_SHARING_VIOLATION` |
| `writeTextFile(path, utf8, createBackup)` | `GetFileAttributesW`, `CopyFileW` (`.bak`), `CreateFileW(GENERIC_WRITE)`, `WriteFile`, `FlushFileBuffers`, `CloseHandle` | Blocks if `FILE_ATTRIBUTE_READONLY`; creates `.bak` before overwrite if enabled; ensures all bytes written; flushes kernel cache |
| `deleteFile(path)` | `GetFileAttributesW`, `DeleteFileW` | Verifies existence first; handles `ERROR_ACCESS_DENIED` (Read-Only or no permission) and `ERROR_SHARING_VIOLATION` (open in another app) |
| `renameFile(oldPath, newNameOnly, outNewPath)` | `GetFileAttributesW` (duplicate check), `MoveFileExW(oldPath, newPath, 0)` | Builds `newPath` in same folder; **explicitly checks** `GetFileAttributesW(newPath) != INVALID_FILE_ATTRIBUTES` before calling `MoveFileExW` to prevent overwriting an existing file |
| `copyFile(srcPath, dstPath, allowOverwrite)` | `GetFileAttributesW`, `CopyFileW(src, dst, !allowOverwrite)` | Copies to destination; verifies overwrite consent first |
| `moveFile(srcPath, dstPath, allowOverwrite)` | `GetFileAttributesW`, `MoveFileExW(src, dst, flags)` | Uses `MOVEFILE_COPY_ALLOWED` so moving across drives (`C:` to `D:`) also works! |
| `getFileInfo(path)` | `GetFullPathNameW`, `GetFileAttributesW`, `CreateFileW` (metadata read), `GetFileSizeEx`, `GetFileTime`, `FileTimeToSystemTime`, `SystemTimeToTzSpecificLocalTime`, `CloseHandle` | Returns complete `FileMetadata` (Name, Full Path, Size, Extension, Last Modified Date, Writable vs Read-Only) |
| `setReadOnly(path, readOnly)` | `GetFileAttributesW`, `SetFileAttributesW` | Lets student demonstrate toggling Read-Only permissions right inside the app! |
| `acquireLock(path, outHandle)` | `CreateFileW(GENERIC_READ, FILE_SHARE_READ, OPEN_EXISTING)`, `LockFileEx` | Optional file-locking feature: keeps an open read handle with restricted sharing so external apps cannot delete/overwrite the active file |
| `releaseLock(handle)` | `UnlockFileEx`, `CloseHandle` | Releases OS lock cleanly before saving, deleting, renaming, or closing |

#### Code: `include/OSFileManager.h`

```cpp
#pragma once
#include "Types.h"
#include "OSLogger.h"

class OSFileManager {
public:
    explicit OSFileManager(OSLogger& loggerRef);

    OperationResult readTextFile(const std::wstring& path,
                                 std::string& outUtf8,
                                 bool& outIsReadOnly);

    OperationResult writeTextFile(const std::wstring& path,
                                  const std::string& utf8Content,
                                  bool createBackup = false);

    OperationResult deleteFile(const std::wstring& path);

    OperationResult renameFile(const std::wstring& oldPath,
                               const std::wstring& newNameOnly,
                               std::wstring& outNewPath);

    OperationResult copyFile(const std::wstring& srcPath,
                             const std::wstring& dstPath,
                             bool allowOverwrite);

    OperationResult moveFile(const std::wstring& srcPath,
                             const std::wstring& dstPath,
                             bool allowOverwrite);

    FileMetadata getFileInfo(const std::wstring& path);
    OperationResult setReadOnly(const std::wstring& path, bool readOnly);

    OperationResult acquireLock(const std::wstring& path, HANDLE& outLockHandle);
    OperationResult releaseLock(HANDLE& lockHandle);

private:
    OSLogger& logger;

    OperationResult makeError(const std::wstring& apiName,
                              DWORD errCode,
                              const std::wstring& context);
};
```

#### Line-by-Line Explanation of `include/OSFileManager.h`

- `explicit OSFileManager(OSLogger& loggerRef);` — Constructor receives a reference (`&`) to our shared `OSLogger`. `explicit` prevents accidental implicit conversions.
- `OSLogger& logger;` — Stores a reference (not a copy!) so every file call writes to the same log file.
- `makeError(...)` — Private helper function inside `OSFileManager` that avoids repeating error-building + logging code in 10 methods.
- Every public method takes paths as `const std::wstring&` and returns `OperationResult` (or `FileMetadata` for `getFileInfo`).

#### Code: `src/OSFileManager.cpp`

```cpp
#include "OSFileManager.h"
#include "StringUtils.h"
#include <iomanip>
#include <sstream>

OSFileManager::OSFileManager(OSLogger& loggerRef) : logger(loggerRef) {}

OperationResult OSFileManager::makeError(const std::wstring& apiName,
                                         DWORD errCode,
                                         const std::wstring& context) {
    OperationResult res;
    res.success = false;
    res.osErrorCode = errCode;
    res.apiName = apiName;
    res.message = StringUtils::formatWindowsError(errCode);
    logger.log(L"ERROR", apiName, context + L" | " + res.message);
    return res;
}

OperationResult OSFileManager::readTextFile(const std::wstring& path,
                                            std::string& outUtf8,
                                            bool& outIsReadOnly) {
    outUtf8.clear();
    outIsReadOnly = false;

    DWORD attrs = GetFileAttributesW(path.c_str());
    if (attrs == INVALID_FILE_ATTRIBUTES) {
        return makeError(L"GetFileAttributesW", GetLastError(), L"Open failed: " + path);
    }
    if ((attrs & FILE_ATTRIBUTE_DIRECTORY) != 0) {
        return makeError(L"GetFileAttributesW", ERROR_ACCESS_DENIED,
                         L"Target is a directory, not a file: " + path);
    }

    outIsReadOnly = (attrs & FILE_ATTRIBUTE_READONLY) != 0;

    HANDLE hFile = CreateFileW(
        path.c_str(),
        GENERIC_READ,
        FILE_SHARE_READ,
        nullptr,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        nullptr);

    if (hFile == INVALID_HANDLE_VALUE) {
        return makeError(L"CreateFileW(READ)", GetLastError(), L"Open failed: " + path);
    }

    LARGE_INTEGER fileSize{};
    if (!GetFileSizeEx(hFile, &fileSize)) {
        DWORD err = GetLastError();
        CloseHandle(hFile);
        return makeError(L"GetFileSizeEx", err, path);
    }

    const LONGLONG maxAllowed = 50LL * 1024LL * 1024LL; // 50 MB safety limit
    if (fileSize.QuadPart > maxAllowed) {
        CloseHandle(hFile);
        OperationResult res;
        res.success = false;
        res.osErrorCode = ERROR_FILE_TOO_LARGE;
        res.apiName = L"GetFileSizeEx";
        res.message = L"File exceeds 50 MB limit for Mini Notepad.";
        logger.log(L"WARN", res.apiName, path + L" | File too large");
        return res;
    }

    size_t bytesToRead = static_cast<size_t>(fileSize.QuadPart);
    outUtf8.resize(bytesToRead);

    size_t totalRead = 0;
    while (totalRead < bytesToRead) {
        DWORD chunk = static_cast<DWORD>(bytesToRead - totalRead);
        DWORD justRead = 0;
        if (!ReadFile(hFile, &outUtf8[totalRead], chunk, &justRead, nullptr)) {
            DWORD err = GetLastError();
            CloseHandle(hFile);
            outUtf8.clear();
            return makeError(L"ReadFile", err, path);
        }
        if (justRead == 0) {
            break; // Reached EOF
        }
        totalRead += justRead;
    }
    outUtf8.resize(totalRead);
    CloseHandle(hFile);

    // Strip optional UTF-8 BOM (EF BB BF) if present
    if (outUtf8.size() >= 3 &&
        static_cast<unsigned char>(outUtf8[0]) == 0xEF &&
        static_cast<unsigned char>(outUtf8[1]) == 0xBB &&
        static_cast<unsigned char>(outUtf8[2]) == 0xBF) {
        outUtf8.erase(0, 3);
    }

    OperationResult res;
    res.success = true;
    res.apiName = L"ReadFile";
    res.bytesTransferred = static_cast<DWORD>(totalRead);
    res.message = L"File opened successfully.";

    std::wostringstream details;
    details << path << L" | bytes=" << totalRead
            << L" | readOnly=" << (outIsReadOnly ? L"YES" : L"NO");
    logger.log(L"INFO", L"CreateFileW+ReadFile", details.str());
    return res;
}

OperationResult OSFileManager::writeTextFile(const std::wstring& path,
                                             const std::string& utf8Content,
                                             bool createBackup) {
    DWORD attrs = GetFileAttributesW(path.c_str());
    bool fileExists = (attrs != INVALID_FILE_ATTRIBUTES);

    if (fileExists) {
        if ((attrs & FILE_ATTRIBUTE_DIRECTORY) != 0) {
            return makeError(L"GetFileAttributesW", ERROR_ACCESS_DENIED,
                             L"Cannot overwrite a directory: " + path);
        }
        if ((attrs & FILE_ATTRIBUTE_READONLY) != 0) {
            OperationResult res;
            res.success = false;
            res.osErrorCode = ERROR_ACCESS_DENIED;
            res.apiName = L"GetFileAttributesW";
            res.message = L"Permission Denied: File is marked Read-Only (FILE_ATTRIBUTE_READONLY).\n"
                          L"Use 'Save As' or remove Read-Only from File Ops.";
            logger.log(L"WARN", L"WriteBlocked(ReadOnly)", path + L" (Error Code: 5)");
            return res;
        }
        if (createBackup) {
            std::wstring bakPath = path + L".bak";
            if (CopyFileW(path.c_str(), bakPath.c_str(), FALSE)) {
                logger.log(L"INFO", L"CopyFileW(.bak)", L"Created backup: " + bakPath);
            } else {
                logger.log(L"WARN", L"CopyFileW(.bak)",
                           L"Backup failed: " + StringUtils::formatWindowsError(GetLastError()));
            }
        }
    }

    HANDLE hFile = CreateFileW(
        path.c_str(),
        GENERIC_WRITE,
        0, // Exclusive access while writing
        nullptr,
        CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,
        nullptr);

    if (hFile == INVALID_HANDLE_VALUE) {
        return makeError(L"CreateFileW(WRITE)", GetLastError(), L"Save failed: " + path);
    }

    size_t totalWritten = 0;
    while (totalWritten < utf8Content.size()) {
        DWORD chunk = static_cast<DWORD>(utf8Content.size() - totalWritten);
        DWORD justWritten = 0;
        if (!WriteFile(hFile, utf8Content.data() + totalWritten, chunk, &justWritten, nullptr)) {
            DWORD err = GetLastError();
            CloseHandle(hFile);
            return makeError(L"WriteFile", err, path);
        }
        totalWritten += justWritten;
    }

    FlushFileBuffers(hFile);
    CloseHandle(hFile);

    OperationResult res;
    res.success = true;
    res.apiName = L"WriteFile";
    res.bytesTransferred = static_cast<DWORD>(totalWritten);
    res.message = L"File saved successfully.";

    logger.log(L"INFO", L"CreateFileW+WriteFile",
               path + L" | bytes=" + std::to_wstring(totalWritten));
    return res;
}

OperationResult OSFileManager::deleteFile(const std::wstring& path) {
    DWORD attrs = GetFileAttributesW(path.c_str());
    if (attrs == INVALID_FILE_ATTRIBUTES) {
        return makeError(L"GetFileAttributesW", GetLastError(), L"Delete failed: " + path);
    }

    if (!DeleteFileW(path.c_str())) {
        return makeError(L"DeleteFileW", GetLastError(), L"Delete failed: " + path);
    }

    OperationResult res;
    res.success = true;
    res.apiName = L"DeleteFileW";
    res.message = L"File deleted permanently.";
    logger.log(L"INFO", L"DeleteFileW", L"Deleted: " + path);
    return res;
}

OperationResult OSFileManager::renameFile(const std::wstring& oldPath,
                                          const std::wstring& newNameOnly,
                                          std::wstring& outNewPath) {
    DWORD oldAttrs = GetFileAttributesW(oldPath.c_str());
    if (oldAttrs == INVALID_FILE_ATTRIBUTES) {
        return makeError(L"GetFileAttributesW", GetLastError(), L"Source missing: " + oldPath);
    }

    std::wstring cleanName = StringUtils::trim(newNameOnly);
    if (cleanName.empty() ||
        cleanName.find(L'\\') != std::wstring::npos ||
        cleanName.find(L'/') != std::wstring::npos) {
        OperationResult res;
        res.success = false;
        res.osErrorCode = ERROR_INVALID_NAME;
        res.apiName = L"RenameCheck";
        res.message = L"Invalid filename. Enter only the new filename without slashes.";
        logger.log(L"WARN", res.apiName, L"Invalid rename target: " + cleanName);
        return res;
    }

    std::wstring dir = StringUtils::getDirectoryPart(oldPath);
    outNewPath = dir.empty() ? cleanName : (dir + L"\\" + cleanName);

    // Explicit Requirement #8 check: Verify no other file already has that name
    if (GetFileAttributesW(outNewPath.c_str()) != INVALID_FILE_ATTRIBUTES) {
        OperationResult res;
        res.success = false;
        res.osErrorCode = ERROR_FILE_EXISTS;
        res.apiName = L"GetFileAttributesW";
        res.message = L"Cannot rename: another file with the name '" + cleanName + L"' already exists.";
        logger.log(L"WARN", L"RenameDuplicateCheck", L"Target already exists: " + outNewPath);
        return res;
    }

    if (!MoveFileExW(oldPath.c_str(), outNewPath.c_str(), 0)) {
        return makeError(L"MoveFileExW(Rename)", GetLastError(),
                         oldPath + L" -> " + outNewPath);
    }

    OperationResult res;
    res.success = true;
    res.apiName = L"MoveFileExW";
    res.message = L"File renamed successfully to: " + cleanName;
    logger.log(L"INFO", L"MoveFileExW(Rename)", oldPath + L" -> " + outNewPath);
    return res;
}

OperationResult OSFileManager::copyFile(const std::wstring& srcPath,
                                        const std::wstring& dstPath,
                                        bool allowOverwrite) {
    BOOL failIfExists = allowOverwrite ? FALSE : TRUE;
    if (!CopyFileW(srcPath.c_str(), dstPath.c_str(), failIfExists)) {
        return makeError(L"CopyFileW", GetLastError(), srcPath + L" -> " + dstPath);
    }

    OperationResult res;
    res.success = true;
    res.apiName = L"CopyFileW";
    res.message = L"File copied successfully.";
    logger.log(L"INFO", L"CopyFileW", srcPath + L" -> " + dstPath);
    return res;
}

OperationResult OSFileManager::moveFile(const std::wstring& srcPath,
                                        const std::wstring& dstPath,
                                        bool allowOverwrite) {
    if (!allowOverwrite &&
        GetFileAttributesW(dstPath.c_str()) != INVALID_FILE_ATTRIBUTES) {
        return makeError(L"GetFileAttributesW", ERROR_FILE_EXISTS,
                         L"Destination already exists: " + dstPath);
    }

    DWORD flags = MOVEFILE_COPY_ALLOWED;
    if (allowOverwrite) {
        flags |= MOVEFILE_REPLACE_EXISTING;
    }

    if (!MoveFileExW(srcPath.c_str(), dstPath.c_str(), flags)) {
        return makeError(L"MoveFileExW(Move)", GetLastError(), srcPath + L" -> " + dstPath);
    }

    OperationResult res;
    res.success = true;
    res.apiName = L"MoveFileExW";
    res.message = L"File moved successfully.";
    logger.log(L"INFO", L"MoveFileExW(Move)", srcPath + L" -> " + dstPath);
    return res;
}

FileMetadata OSFileManager::getFileInfo(const std::wstring& path) {
    FileMetadata meta;
    if (path.empty()) {
        return meta;
    }

    DWORD attrs = GetFileAttributesW(path.c_str());
    if (attrs == INVALID_FILE_ATTRIBUTES) {
        logger.log(L"WARN", L"GetFileAttributesW", L"Metadata check missing: " + path);
        return meta;
    }

    wchar_t fullBuf[MAX_PATH] = {};
    DWORD fullLen = GetFullPathNameW(path.c_str(), MAX_PATH, fullBuf, nullptr);
    meta.fullPath = (fullLen > 0) ? std::wstring(fullBuf, fullLen) : path;
    meta.fileName = StringUtils::getFileNamePart(meta.fullPath);
    meta.extension = StringUtils::getExtensionPart(meta.fullPath);
    if (meta.extension.empty()) {
        meta.extension = L"(none)";
    }

    meta.exists = true;
    meta.rawAttributes = attrs;
    meta.isReadOnly = (attrs & FILE_ATTRIBUTE_READONLY) != 0;
    meta.isHidden = (attrs & FILE_ATTRIBUTE_HIDDEN) != 0;
    meta.isDirectory = (attrs & FILE_ATTRIBUTE_DIRECTORY) != 0;

    HANDLE hFile = CreateFileW(
        meta.fullPath.c_str(),
        GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        nullptr,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        nullptr);

    if (hFile != INVALID_HANDLE_VALUE) {
        LARGE_INTEGER size{};
        if (GetFileSizeEx(hFile, &size)) {
            meta.sizeBytes = static_cast<uint64_t>(size.QuadPart);
        }

        FILETIME ftWrite{};
        if (GetFileTime(hFile, nullptr, nullptr, &ftWrite)) {
            SYSTEMTIME utcTime{};
            SYSTEMTIME localTime{};
            if (FileTimeToSystemTime(&ftWrite, &utcTime) &&
                SystemTimeToTzSpecificLocalTime(nullptr, &utcTime, &localTime)) {
                std::wostringstream oss;
                oss << std::setw(4) << std::setfill(L'0') << localTime.wYear << L'-'
                    << std::setw(2) << std::setfill(L'0') << localTime.wMonth << L'-'
                    << std::setw(2) << std::setfill(L'0') << localTime.wDay << L' '
                    << std::setw(2) << std::setfill(L'0') << localTime.wHour << L':'
                    << std::setw(2) << std::setfill(L'0') << localTime.wMinute << L':'
                    << std::setw(2) << std::setfill(L'0') << localTime.wSecond;
                meta.lastModified = oss.str();
            }
        }
        CloseHandle(hFile);
    }

    logger.log(L"INFO", L"GetFileAttributesW+GetFileTime", L"Inspected: " + meta.fullPath);
    return meta;
}

OperationResult OSFileManager::setReadOnly(const std::wstring& path, bool readOnly) {
    DWORD attrs = GetFileAttributesW(path.c_str());
    if (attrs == INVALID_FILE_ATTRIBUTES) {
        return makeError(L"GetFileAttributesW", GetLastError(), path);
    }

    DWORD newAttrs = readOnly ? (attrs | FILE_ATTRIBUTE_READONLY)
                              : (attrs & ~FILE_ATTRIBUTE_READONLY);

    if (!SetFileAttributesW(path.c_str(), newAttrs)) {
        return makeError(L"SetFileAttributesW", GetLastError(), path);
    }

    OperationResult res;
    res.success = true;
    res.apiName = L"SetFileAttributesW";
    res.message = readOnly ? L"File marked as Read-Only." : L"File marked as Writable.";
    logger.log(L"INFO", L"SetFileAttributesW",
               path + L" -> " + (readOnly ? L"READONLY" : L"WRITABLE"));
    return res;
}

OperationResult OSFileManager::acquireLock(const std::wstring& path, HANDLE& outLockHandle) {
    releaseLock(outLockHandle);

    HANDLE hFile = CreateFileW(
        path.c_str(),
        GENERIC_READ,
        FILE_SHARE_READ, // Others may read, but cannot write or delete
        nullptr,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        nullptr);

    if (hFile == INVALID_HANDLE_VALUE) {
        return makeError(L"CreateFileW(Lock)", GetLastError(), path);
    }

    OVERLAPPED ov{};
    if (!LockFileEx(hFile, LOCKFILE_FAIL_IMMEDIATELY, 0, MAXDWORD, MAXDWORD, &ov)) {
        DWORD err = GetLastError();
        CloseHandle(hFile);
        return makeError(L"LockFileEx", err, path);
    }

    outLockHandle = hFile;
    OperationResult res;
    res.success = true;
    res.apiName = L"LockFileEx";
    res.message = L"OS File Lock acquired (other programs cannot modify or delete this file).";
    logger.log(L"INFO", L"LockFileEx", L"Locked: " + path);
    return res;
}

OperationResult OSFileManager::releaseLock(HANDLE& lockHandle) {
    OperationResult res;
    res.success = true;
    res.apiName = L"UnlockFileEx";

    if (lockHandle == INVALID_HANDLE_VALUE) {
        res.message = L"No active lock.";
        return res;
    }

    OVERLAPPED ov{};
    UnlockFileEx(lockHandle, 0, MAXDWORD, MAXDWORD, &ov);
    CloseHandle(lockHandle);
    lockHandle = INVALID_HANDLE_VALUE;

    res.message = L"OS File Lock released.";
    logger.log(L"INFO", L"UnlockFileEx+CloseHandle", L"Released active file lock");
    return res;
}
```

#### Line-by-Line Explanation of `src/OSFileManager.cpp`

- `makeError`: Centralizes `GetLastError()`, translates it via `StringUtils::formatWindowsError()`, logs an `ERROR` line, and returns an `OperationResult` so no error check is ever forgotten.
- `readTextFile`:
  - Checks `GetFileAttributesW` first so we detect missing files, folders, and `FILE_ATTRIBUTE_READONLY` immediately.
  - Opens with `CreateFileW(..., GENERIC_READ, FILE_SHARE_READ, ...)` and reads `GetFileSizeEx`.
  - Uses a `while (totalRead < bytesToRead)` loop with `ReadFile` (robust I/O practice because OS reads can return fewer bytes than requested in one call).
  - Always calls `CloseHandle(hFile)` on every exit path!
  - Strips the optional 3-byte UTF-8 BOM (`EF BB BF`) created by some Windows editors so invisible characters don't appear at index 0.
- `writeTextFile`:
  - Blocks writing if `(attrs & FILE_ATTRIBUTE_READONLY) != 0` and explains why (`Error Code: 5`).
  - If `createBackup` is enabled on an existing file, runs `CopyFileW(path, path + L".bak", FALSE)` first.
  - Opens with `dwShareMode = 0` (exclusive lock during write) and `CREATE_ALWAYS`, writes all bytes with `WriteFile`, calls `FlushFileBuffers(hFile)` so the OS pushes data from RAM cache to disk, then calls `CloseHandle(hFile)`.
- `deleteFile`: Checks existence, calls `DeleteFileW`, and catches permission/sharing errors cleanly.
- `renameFile`:
  - Prevents empty names or folder separators (`\`, `/`) so rename stays inside the same folder.
  - Explicitly verifies `GetFileAttributesW(outNewPath) == INVALID_FILE_ATTRIBUTES` before calling `MoveFileExW(old, new, 0)` to guarantee no existing file is overwritten.
- `copyFile` & `moveFile`:
  - `CopyFileW(..., failIfExists)` respects the user's overwrite decision.
  - `MoveFileExW` includes `MOVEFILE_COPY_ALLOWED` so moving across drives (e.g., `C:` to `D:`) copies and deletes automatically.
- `getFileInfo`:
  - Uses `GetFullPathNameW` to resolve relative paths into full paths, reads attributes, opens a short-lived metadata handle to read `GetFileSizeEx` and `GetFileTime`, converts UTC `FILETIME` to local Yemen time (`SystemTimeToTzSpecificLocalTime`), and closes the handle.
- `setReadOnly`:
  - Uses bitwise OR (`attrs | FILE_ATTRIBUTE_READONLY`) to turn Read-Only ON, and bitwise AND-NOT (`attrs & ~FILE_ATTRIBUTE_READONLY`) to turn Read-Only OFF without erasing other attributes!
- `acquireLock` & `releaseLock`:
  - Opens with `FILE_SHARE_READ` + `LockFileEx` so external apps can still view the file if needed, while Windows blocks writes or deletions until `UnlockFileEx` + `CloseHandle` releases the lock.

---

### 6.5 `include/DocumentState.h` & `src/DocumentState.cpp` — Thread-Safe Document & Text Operations

#### Code: `include/DocumentState.h`

```cpp
#pragma once
#include "Types.h"
#include <mutex>
#include <string>

class DocumentState {
public:
    void resetToNew();
    void setLoadedDocument(const std::wstring& path,
                           const std::string& utf8,
                           bool isFileReadOnly);
    void updateContentFromUI(const std::string& newUtf8);
    void markSaved(const std::wstring& path, bool isFileReadOnly);
    void setCurrentPath(const std::wstring& path);
    void setReadOnlyFlag(bool isFileReadOnly);

    bool isDirty() const;
    bool isReadOnly() const;
    std::wstring getCurrentPath() const;
    std::wstring getDisplayTitle() const;

    void setLockHandle(HANDLE h);
    HANDLE getLockHandle() const;
    HANDLE takeLockHandle();

    void getSnapshotForAutoSave(std::wstring& outPath,
                                std::string& outContent,
                                bool& outIsReadOnly,
                                bool& outShouldSave) const;
    void clearAutoSaveFlag();

    static TextStats computeStats(const std::wstring& text, size_t caretPos = 0);
    static bool findNext(const std::wstring& text,
                         const std::wstring& query,
                         size_t startPos,
                         bool matchCase,
                         size_t& outFoundPos);
    static size_t replaceAll(std::wstring& text,
                             const std::wstring& query,
                             const std::wstring& replacement,
                             bool matchCase);

private:
    mutable std::mutex docMutex;
    std::wstring currentPath;
    std::string contentUtf8;
    bool dirty = false;
    bool readOnly = false;
    bool needsAutoSave = false;
    HANDLE activeLockHandle = INVALID_HANDLE_VALUE;
};
```

#### Line-by-Line Explanation of `include/DocumentState.h`

- `mutable std::mutex docMutex;` — Guards all document fields so the Main UI thread and Background Auto-Save thread never read/write at the exact same instant.
- `dirty` — Tracks whether unsaved edits exist (`true` -> show `*` in window title and prompt before closing).
- `needsAutoSave` — Tracks whether edits happened since the last auto-save snapshot (prevents Auto-Save from rewriting identical bytes every 15 seconds!).
- `activeLockHandle` — Remembers the open OS file lock handle (`INVALID_HANDLE_VALUE` when unlocked). `takeLockHandle()` safely transfers ownership out before closing/unlocking.
- `static` helpers (`computeStats`, `findNext`, `replaceAll`) — Marked `static` because they operate purely on strings passed to them without needing to lock `docMutex`.

#### Code: `src/DocumentState.cpp`

```cpp
#include "DocumentState.h"
#include "StringUtils.h"
#include <cwctype>

namespace {

bool equalsChar(wchar_t a, wchar_t b, bool matchCase) {
    if (matchCase) {
        return a == b;
    }
    return std::towlower(static_cast<wint_t>(a)) ==
           std::towlower(static_cast<wint_t>(b));
}

size_t findSubstring(const std::wstring& text,
                     const std::wstring& query,
                     size_t startPos,
                     bool matchCase) {
    if (query.empty() || text.size() < query.size() || startPos > text.size() - query.size()) {
        return std::wstring::npos;
    }
    for (size_t i = startPos; i <= text.size() - query.size(); ++i) {
        bool allMatch = true;
        for (size_t j = 0; j < query.size(); ++j) {
            if (!equalsChar(text[i + j], query[j], matchCase)) {
                allMatch = false;
                break;
            }
        }
        if (allMatch) {
            return i;
        }
    }
    return std::wstring::npos;
}

} // namespace

void DocumentState::resetToNew() {
    std::lock_guard<std::mutex> lock(docMutex);
    currentPath.clear();
    contentUtf8.clear();
    dirty = false;
    readOnly = false;
    needsAutoSave = false;
}

void DocumentState::setLoadedDocument(const std::wstring& path,
                                      const std::string& utf8,
                                      bool isFileReadOnly) {
    std::lock_guard<std::mutex> lock(docMutex);
    currentPath = path;
    contentUtf8 = utf8;
    dirty = false;
    readOnly = isFileReadOnly;
    needsAutoSave = false;
}

void DocumentState::updateContentFromUI(const std::string& newUtf8) {
    std::lock_guard<std::mutex> lock(docMutex);
    contentUtf8 = newUtf8;
    dirty = true;
    needsAutoSave = true;
}

void DocumentState::markSaved(const std::wstring& path, bool isFileReadOnly) {
    std::lock_guard<std::mutex> lock(docMutex);
    currentPath = path;
    dirty = false;
    readOnly = isFileReadOnly;
    needsAutoSave = false;
}

void DocumentState::setCurrentPath(const std::wstring& path) {
    std::lock_guard<std::mutex> lock(docMutex);
    currentPath = path;
}

void DocumentState::setReadOnlyFlag(bool isFileReadOnly) {
    std::lock_guard<std::mutex> lock(docMutex);
    readOnly = isFileReadOnly;
}

bool DocumentState::isDirty() const {
    std::lock_guard<std::mutex> lock(docMutex);
    return dirty;
}

bool DocumentState::isReadOnly() const {
    std::lock_guard<std::mutex> lock(docMutex);
    return readOnly;
}

std::wstring DocumentState::getCurrentPath() const {
    std::lock_guard<std::mutex> lock(docMutex);
    return currentPath;
}

std::wstring DocumentState::getDisplayTitle() const {
    std::lock_guard<std::mutex> lock(docMutex);
    std::wstring name = currentPath.empty()
                            ? L"Untitled"
                            : StringUtils::getFileNamePart(currentPath);
    if (dirty) {
        name = L"*" + name;
    }
    if (readOnly) {
        name += L" [Read-Only]";
    }
    return name + L" - Mini Notepad (OS Project)";
}

void DocumentState::setLockHandle(HANDLE h) {
    std::lock_guard<std::mutex> lock(docMutex);
    activeLockHandle = h;
}

HANDLE DocumentState::getLockHandle() const {
    std::lock_guard<std::mutex> lock(docMutex);
    return activeLockHandle;
}

HANDLE DocumentState::takeLockHandle() {
    std::lock_guard<std::mutex> lock(docMutex);
    HANDLE h = activeLockHandle;
    activeLockHandle = INVALID_HANDLE_VALUE;
    return h;
}

void DocumentState::getSnapshotForAutoSave(std::wstring& outPath,
                                           std::string& outContent,
                                           bool& outIsReadOnly,
                                           bool& outShouldSave) const {
    std::lock_guard<std::mutex> lock(docMutex);
    outShouldSave = (dirty && needsAutoSave);
    if (outShouldSave) {
        outPath = currentPath;
        outContent = contentUtf8;
        outIsReadOnly = readOnly;
    }
}

void DocumentState::clearAutoSaveFlag() {
    std::lock_guard<std::mutex> lock(docMutex);
    needsAutoSave = false;
}

TextStats DocumentState::computeStats(const std::wstring& text, size_t caretPos) {
    TextStats stats;
    bool inWord = false;
    size_t clampedCaret = (caretPos <= text.size()) ? caretPos : text.size();

    for (size_t i = 0; i < text.size(); ++i) {
        wchar_t ch = text[i];

        if (i < clampedCaret) {
            if (ch == L'\n') {
                stats.currentLine++;
                stats.currentColumn = 1;
            } else if (ch != L'\r') {
                stats.currentColumn++;
            }
        }

        if (ch == L'\r') {
            continue;
        }

        if (ch == L'\n') {
            stats.lines++;
            inWord = false;
        } else {
            stats.characters++;
            if (std::iswspace(static_cast<wint_t>(ch))) {
                inWord = false;
            } else if (!inWord) {
                inWord = true;
                stats.words++;
            }
        }
    }
    return stats;
}

bool DocumentState::findNext(const std::wstring& text,
                             const std::wstring& query,
                             size_t startPos,
                             bool matchCase,
                             size_t& outFoundPos) {
    if (query.empty()) {
        return false;
    }
    size_t pos = findSubstring(text, query, startPos, matchCase);
    if (pos == std::wstring::npos && startPos > 0) {
        // Wrap around from the beginning of the document
        pos = findSubstring(text, query, 0, matchCase);
    }
    if (pos == std::wstring::npos) {
        return false;
    }
    outFoundPos = pos;
    return true;
}

size_t DocumentState::replaceAll(std::wstring& text,
                                 const std::wstring& query,
                                 const std::wstring& replacement,
                                 bool matchCase) {
    if (query.empty()) {
        return 0;
    }
    size_t count = 0;
    size_t pos = 0;
    std::wstring rebuilt;
    rebuilt.reserve(text.size());

    while (pos < text.size()) {
        size_t matchPos = findSubstring(text, query, pos, matchCase);
        if (matchPos == std::wstring::npos) {
            rebuilt.append(text.substr(pos));
            break;
        }
        rebuilt.append(text.substr(pos, matchPos - pos));
        rebuilt.append(replacement);
        pos = matchPos + query.size();
        count++;
    }

    if (count > 0) {
        text.swap(rebuilt);
    }
    return count;
}
```

#### Line-by-Line Explanation of `src/DocumentState.cpp`

- `namespace { ... }` (anonymous namespace) — Helper functions `equalsChar` and `findSubstring` stay private to `DocumentState.cpp` only.
- `getSnapshotForAutoSave` — Locks `docMutex`, copies `currentPath` and `contentUtf8` **if and only if** `dirty && needsAutoSave` is true, and immediately unlocks when exiting the function. The Auto-Save thread then writes to disk *outside* the lock!
- `computeStats` — Walks through the text in a single fast pass: skips `\r` so `\r\n` doesn't count as two characters, counts words using an `inWord` state flag, and calculates `currentLine` / `currentColumn` from `caretPos`.
- `findNext` — Searches from `startPos` forward; if not found, automatically wraps around from index `0` just like Notepad.
- `replaceAll` — Builds a new string `rebuilt` in one pass instead of calling `erase/insert` repeatedly (prevents infinite loops if `replacement` contains `query`, e.g., replacing `"a"` with `"aa"`!).

---

### 6.6 `include/AutoSaveWorker.h` & `src/AutoSaveWorker.cpp` — Background Thread Manager

#### Code: `include/AutoSaveWorker.h`

```cpp
#pragma once
#include "DocumentState.h"
#include "OSFileManager.h"
#include "OSLogger.h"
#include <atomic>
#include <condition_variable>
#include <mutex>
#include <thread>

class AutoSaveWorker {
public:
    AutoSaveWorker(DocumentState& doc,
                   OSFileManager& fm,
                   OSLogger& log,
                   const std::wstring& fallbackDir);
    ~AutoSaveWorker();

    void start(HWND hMainWnd, UINT notifyMessageId);
    void stop();

    void setEnabled(bool on);
    bool isEnabled() const;
    void setIntervalSeconds(int seconds);

private:
    void runLoop();

    DocumentState& docState;
    OSFileManager& fileManager;
    OSLogger& logger;
    std::wstring recoveryDir;

    HWND notifyHwnd = nullptr;
    UINT notifyMsg = 0;

    std::thread workerThread;
    std::mutex cvMutex;
    std::condition_variable cv;
    std::atomic<bool> stopRequested{false};
    std::atomic<bool> enabled{true};
    std::atomic<int> intervalSeconds{15};
};
```

#### Line-by-Line Explanation of `include/AutoSaveWorker.h`

- `std::thread workerThread` — The actual background OS thread object.
- `std::mutex cvMutex` + `std::condition_variable cv` — Work together so the background thread can sleep for 15 seconds while staying ready to wake up **instantly** when `stop()` is called.
- `std::atomic<bool> stopRequested{false}` — Thread-safe boolean flag without needing a mutex.
- `~AutoSaveWorker()` — Calls `stop()` automatically on destruction so the program never crashes with `std::terminate` on exit.

#### Code: `src/AutoSaveWorker.cpp`

```cpp
#include "AutoSaveWorker.h"
#include <chrono>

AutoSaveWorker::AutoSaveWorker(DocumentState& doc,
                               OSFileManager& fm,
                               OSLogger& log,
                               const std::wstring& fallbackDir)
    : docState(doc),
      fileManager(fm),
      logger(log),
      recoveryDir(fallbackDir) {}

AutoSaveWorker::~AutoSaveWorker() {
    stop();
}

void AutoSaveWorker::start(HWND hMainWnd, UINT notifyMessageId) {
    if (workerThread.joinable()) {
        return;
    }
    notifyHwnd = hMainWnd;
    notifyMsg = notifyMessageId;
    stopRequested = false;
    workerThread = std::thread(&AutoSaveWorker::runLoop, this);
    logger.log(L"INFO", L"std::thread", L"Auto-Save background thread started.");
}

void AutoSaveWorker::stop() {
    stopRequested = true;
    cv.notify_all();
    if (workerThread.joinable()) {
        workerThread.join();
        logger.log(L"INFO", L"std::thread::join", L"Auto-Save thread stopped cleanly.");
    }
}

void AutoSaveWorker::setEnabled(bool on) {
    enabled = on;
    logger.log(L"INFO", L"AutoSaveConfig", on ? L"Auto-Save Enabled" : L"Auto-Save Disabled");
}

bool AutoSaveWorker::isEnabled() const {
    return enabled.load();
}

void AutoSaveWorker::setIntervalSeconds(int seconds) {
    if (seconds >= 5) {
        intervalSeconds = seconds;
    }
}

void AutoSaveWorker::runLoop() {
    while (!stopRequested.load()) {
        std::unique_lock<std::mutex> lock(cvMutex);
        cv.wait_for(
            lock,
            std::chrono::seconds(intervalSeconds.load()),
            [this]() { return stopRequested.load(); });
        lock.unlock();

        if (stopRequested.load()) {
            break;
        }
        if (!enabled.load()) {
            continue;
        }

        std::wstring path;
        std::string content;
        bool isReadOnly = false;
        bool shouldSave = false;
        docState.getSnapshotForAutoSave(path, content, isReadOnly, shouldSave);

        if (!shouldSave) {
            continue;
        }

        std::wstring targetPath =
            (path.empty() || isReadOnly)
                ? (recoveryDir + L"\\autosave_untitled.tmp")
                : (path + L".autosave");

        OperationResult res = fileManager.writeTextFile(targetPath, content, false);
        if (res.success) {
            docState.clearAutoSaveFlag();
            logger.log(L"INFO", L"AutoSaveThread",
                       L"Saved recovery file: " + targetPath);
            if (notifyHwnd != nullptr && notifyMsg != 0) {
                PostMessageW(notifyHwnd, notifyMsg, 0, 0);
            }
        }
    }
}
```

#### Line-by-Line Explanation of `src/AutoSaveWorker.cpp`

- `start`: Spawns the background OS thread running `this->runLoop()`.
- `stop`: Sets `stopRequested = true`, rings the alarm via `cv.notify_all()`, and waits via `workerThread.join()` until the background thread finishes any write in progress.
- `runLoop`:
  - `cv.wait_for(..., [this]() { return stopRequested.load(); })` sleeps for 15 seconds, **unless** `stopRequested` becomes true — in which case it returns immediately (0 ms exit lag!).
  - Calls `docState.getSnapshotForAutoSave(...)` to grab a quick copy under mutex protection.
  - Writes recovery copy to `path + L".autosave"` (or `autosave_untitled.tmp` if untitled or Read-Only so we never overwrite a Read-Only file!) and notifies the GUI safely with `PostMessageW`.

---

### 6.7 `include/MainWindow.h` & `src/MainWindow.cpp` — Native Win32 GUI

#### Visual Layout Diagram
```text
+-----------------------------------------------------------------------------+
| [Untitled - Mini Notepad (OS Project)]                            [_][O][X] |
+-----------------------------------------------------------------------------+
| File | Edit | File Ops | Tools | View | Help                                |
+-----------------------------------------------------------------------------+
|                                                                             |
|  (Main Text Area: Win32 EDIT Control - Multi-line, Scrollbars, Ctrl+C/V/X)  |
|  Supports Arabic & English UTF-16 text, text selection, Undo, Fonts,        |
|  and Light/Dark Mode colors!                                                |
|                                                                             |
|                                                                             |
+-----------------------------------------------------------------------------+
| Live OS Activity Log (Collapsible Bottom Pane - Optional/Toggleable!)       |
| [19:32:10] [TID:4120] [INFO] CreateFileW -> Opened notes.txt (HANDLE 0x1A4) |
| [19:32:10] [TID:4120] [INFO] ReadFile    -> Read 248 bytes                  |
| [19:32:25] [TID:8844] [INFO] AutoSave    -> Saved notes.txt.autosave        |
+-----------------------------------------------------------------------------+
| Ln 3, Col 12 | Words: 42 | Chars: 215 | Status: Modified* | [Writable]      |
+-----------------------------------------------------------------------------+
```

#### Menu Bar Structure (Maps 1-to-1 with All PDF Requirements)
1. **File (`ملف`)** — `New`, `Open...`, `Recent Files >`, `Save`, `Save As...`, `Exit`
2. **Edit (`تحرير`)** — `Undo`, `Cut`, `Copy`, `Paste`, `Delete Selection`, `Select All`, `Find & Replace...`
3. **File Ops (`إدارة الملفات`)** — `Delete a File...`, `Rename a File...`, `Copy a File...`, `Move a File...`, `File Properties / Info...`, `Toggle Read-Only Attribute...`, `Toggle File Lock on Open File`
4. **Tools (`أدوات`)** — `Auto-Save Enabled (15s)`, `Create Backup (.bak) on Save`, `Open OS Log File (notepad_os.log)`
5. **View (`عرض`)** — `Font & Text Color...`, `Toggle Dark Mode`, `Show/Hide Live OS Log Panel`
6. **Help (`مساعدة`)** — `OS Concepts Used in This Project`, `About`

#### Code: `include/MainWindow.h`

```cpp
#pragma once
#include "AutoSaveWorker.h"
#include "DocumentState.h"
#include "OSFileManager.h"
#include "OSLogger.h"
#include <string>
#include <vector>

constexpr UINT WM_APP_NEW_LOG = WM_APP + 1;
constexpr UINT WM_APP_AUTOSAVE_DONE = WM_APP + 2;

class MainWindow {
public:
    MainWindow(HINSTANCE hInst,
               DocumentState& doc,
               OSFileManager& fm,
               OSLogger& log,
               AutoSaveWorker& autoSaveRef,
               const std::wstring& appDirectory);
    ~MainWindow();

    bool create(int nCmdShow);
    HWND getHwnd() const { return hwnd; }
    HACCEL getAccelTable() const { return hAccel; }

private:
    static LRESULT CALLBACK staticWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
    LRESULT handleMessage(UINT msg, WPARAM wParam, LPARAM lParam);

    void createMenuBar();
    void createControls();
    void createAccelerators();
    void layoutChildren();

    // Core PDF Operations (#1 - #10)
    void actionNewFile();
    void actionOpenFile(const std::wstring& preselectedPath = L"");
    bool actionSaveFile();
    bool actionSaveAsFile();
    bool confirmDiscardIfDirty();
    void actionDeleteFile();
    void actionRenameFile();
    void actionCopyFile();
    void actionMoveFile();
    void actionShowFileInfo();
    void actionToggleReadOnly();
    void actionToggleFileLock();

    // Bonus Operations
    void actionFindReplace(bool showReplace);
    void actionChooseFont();
    void actionToggleDarkMode();
    void actionToggleLogPanel();
    void actionToggleAutoSave();
    void actionToggleBackup();
    void actionOpenLogFile();

    // Helpers
    std::wstring getEditTextWide() const;
    void setEditTextSafely(const std::wstring& text);
    void syncDocumentFromEdit();
    void updateTitleAndStatus(const std::wstring& autoSaveBadge = L"");
    void appendPendingLogEntries();
    void checkStartupRecovery();
    void cleanupAutoSaveRecoveryFile(const std::wstring& docPath);

    void loadRecentFiles();
    void saveRecentFiles() const;
    void addRecentFile(const std::wstring& path);
    void rebuildRecentMenu();

    bool pickOpenPath(std::wstring& outPath, const wchar_t* title);
    bool pickSavePath(std::wstring& outPath, const wchar_t* title, const std::wstring& defaultName = L"");

    HINSTANCE hInstance = nullptr;
    HWND hwnd = nullptr;
    HWND hEdit = nullptr;
    HWND hLogEdit = nullptr;
    HWND hStatusBar = nullptr;
    HMENU hMenuBar = nullptr;
    HMENU hRecentMenu = nullptr;
    HACCEL hAccel = nullptr;

    HFONT hEditorFont = nullptr;
    HFONT hLogFont = nullptr;
    LOGFONTW currentLogFont{};
    COLORREF textColor = RGB(0, 0, 0);
    HBRUSH hDarkBrush = nullptr;

    bool darkMode = false;
    bool logPanelVisible = true;
    bool backupEnabled = true;
    bool fileLockEnabled = false;
    bool isProgrammaticEdit = false;

    std::wstring appDir;
    std::vector<std::wstring> recentFiles;
    std::wstring lastFindQuery;
    std::wstring lastReplaceText;
    bool lastMatchCase = false;

    DocumentState& docState;
    OSFileManager& fileManager;
    OSLogger& logger;
    AutoSaveWorker& autoSave;
};
```

#### Line-by-Line Explanation of `include/MainWindow.h`

- `WM_APP_NEW_LOG` & `WM_APP_AUTOSAVE_DONE` — Custom Windows messages (`WM_APP + N`) used by background threads to notify the UI safely via `PostMessageW`.
- `staticWndProc` + `handleMessage` — Win32 requires a `static` callback function (`staticWndProc`). We attach the C++ `MainWindow*` (`this`) pointer to the `HWND` using `SetWindowLongPtrW` during `WM_NCCREATE`, so every message forwards cleanly to `this->handleMessage(...)`.
- `isProgrammaticEdit` — Prevents `SetWindowTextW` (called when opening or clearing a file) from triggering `EN_CHANGE` and falsely marking a clean file as `Modified*`.
- `hEditorFont`, `hLogFont`, `hDarkBrush` — GDI handles we clean up in `~MainWindow()` so no graphics resources leak.

#### Code: `src/MainWindow.cpp`

```cpp
#include "MainWindow.h"
#include "StringUtils.h"
#include <commctrl.h>
#include <commdlg.h>
#include <sstream>

namespace {

constexpr int IDC_MAIN_EDIT = 101;
constexpr int IDC_LOG_EDIT = 102;
constexpr int IDC_STATUSBAR = 103;

enum MenuId : WORD {
    IDM_FILE_NEW = 1001,
    IDM_FILE_OPEN,
    IDM_FILE_SAVE,
    IDM_FILE_SAVEAS,
    IDM_FILE_EXIT,

    IDM_EDIT_UNDO = 1101,
    IDM_EDIT_CUT,
    IDM_EDIT_COPY,
    IDM_EDIT_PASTE,
    IDM_EDIT_DELETE,
    IDM_EDIT_SELECTALL,
    IDM_EDIT_FIND,
    IDM_EDIT_REPLACE,

    IDM_OPS_DELETE = 1201,
    IDM_OPS_RENAME,
    IDM_OPS_COPY,
    IDM_OPS_MOVE,
    IDM_OPS_INFO,
    IDM_OPS_TOGGLE_RO,
    IDM_OPS_TOGGLE_LOCK,

    IDM_TOOLS_AUTOSAVE = 1301,
    IDM_TOOLS_BACKUP,
    IDM_TOOLS_OPEN_LOG,

    IDM_VIEW_FONT = 1401,
    IDM_VIEW_DARKMODE,
    IDM_VIEW_LOGPANEL,

    IDM_HELP_OS_CONCEPTS = 1501,
    IDM_HELP_ABOUT,

    IDM_RECENT_BASE = 2000
};

// Lightweight modal text-input dialog (used for Rename without needing .rc files)
struct InputDlgState {
    HWND hEdit = nullptr;
    bool accepted = false;
    bool closed = false;
    std::wstring result;
};

LRESULT CALLBACK inputDlgProc(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam) {
    auto* state = reinterpret_cast<InputDlgState*>(GetWindowLongPtrW(dlg, GWLP_USERDATA));
    switch (msg) {
    case WM_CREATE: {
        auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
        SetWindowLongPtrW(dlg, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(cs->lpCreateParams));
        return 0;
    }
    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK && state) {
            int len = GetWindowTextLengthW(state->hEdit);
            std::wstring buf(static_cast<size_t>(len + 1), L'\0');
            GetWindowTextW(state->hEdit, &buf[0], len + 1);
            buf.resize(static_cast<size_t>(len));
            state->result = buf;
            state->accepted = true;
            state->closed = true;
            DestroyWindow(dlg);
            return 0;
        }
        if (LOWORD(wParam) == IDCANCEL && state) {
            state->accepted = false;
            state->closed = true;
            DestroyWindow(dlg);
            return 0;
        }
        break;
    case WM_CLOSE:
        if (state) {
            state->accepted = false;
            state->closed = true;
        }
        DestroyWindow(dlg);
        return 0;
    }
    return DefWindowProcW(dlg, msg, wParam, lParam);
}

bool showInputDialog(HWND owner,
                     HINSTANCE hInst,
                     const std::wstring& title,
                     const std::wstring& prompt,
                     const std::wstring& initialText,
                     std::wstring& outText) {
    static bool registered = false;
    const wchar_t* clsName = L"MiniNotepadInputDlgClass";
    if (!registered) {
        WNDCLASSW wc{};
        wc.lpfnWndProc = inputDlgProc;
        wc.hInstance = hInst;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);
        wc.lpszClassName = clsName;
        RegisterClassW(&wc);
        registered = true;
    }

    InputDlgState state;
    HWND dlg = CreateWindowExW(
        WS_EX_DLGMODALFRAME, clsName, title.c_str(),
        WS_POPUP | WS_CAPTION | WS_SYSMENU,
        CW_USEDEFAULT, CW_USEDEFAULT, 420, 165,
        owner, nullptr, hInst, &state);
    if (!dlg) {
        return false;
    }

    RECT rcOwner{};
    GetWindowRect(owner, &rcOwner);
    int x = rcOwner.left + ((rcOwner.right - rcOwner.left) - 420) / 2;
    int y = rcOwner.top + ((rcOwner.bottom - rcOwner.top) - 165) / 2;
    SetWindowPos(dlg, nullptr, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER);

    HFONT hSysFont = reinterpret_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
    HWND lbl = CreateWindowExW(0, L"STATIC", prompt.c_str(),
                               WS_CHILD | WS_VISIBLE, 15, 15, 375, 22,
                               dlg, nullptr, hInst, nullptr);
    state.hEdit = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", initialText.c_str(),
                                  WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL, 15, 42, 375, 25,
                                  dlg, nullptr, hInst, nullptr);
    HWND btnOk = CreateWindowExW(0, L"BUTTON", L"OK",
                                 WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON, 220, 82, 80, 28,
                                 dlg, reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDOK)), hInst, nullptr);
    HWND btnCancel = CreateWindowExW(0, L"BUTTON", L"Cancel",
                                     WS_CHILD | WS_VISIBLE, 310, 82, 80, 28,
                                     dlg, reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDCANCEL)), hInst, nullptr);

    SendMessageW(lbl, WM_SETFONT, reinterpret_cast<WPARAM>(hSysFont), TRUE);
    SendMessageW(state.hEdit, WM_SETFONT, reinterpret_cast<WPARAM>(hSysFont), TRUE);
    SendMessageW(btnOk, WM_SETFONT, reinterpret_cast<WPARAM>(hSysFont), TRUE);
    SendMessageW(btnCancel, WM_SETFONT, reinterpret_cast<WPARAM>(hSysFont), TRUE);

    EnableWindow(owner, FALSE);
    ShowWindow(dlg, SW_SHOW);
    SetFocus(state.hEdit);
    SendMessageW(state.hEdit, EM_SETSEL, 0, -1);

    MSG msg{};
    while (!state.closed && GetMessageW(&msg, nullptr, 0, 0)) {
        if (msg.message == WM_KEYDOWN && msg.wParam == VK_RETURN) {
            SendMessageW(dlg, WM_COMMAND, IDOK, 0);
            continue;
        }
        if (msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE) {
            SendMessageW(dlg, WM_COMMAND, IDCANCEL, 0);
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    EnableWindow(owner, TRUE);
    SetForegroundWindow(owner);
    if (state.accepted) {
        outText = state.result;
    }
    return state.accepted;
}

// Find & Replace modal dialog
struct FindDlgState {
    HWND hTargetEdit = nullptr;
    HWND hFindBox = nullptr;
    HWND hReplaceBox = nullptr;
    HWND hMatchCase = nullptr;
    std::wstring* pFindQuery = nullptr;
    std::wstring* pReplaceText = nullptr;
    bool* pMatchCase = nullptr;
    bool replacedAnything = false;
    bool closed = false;
};

constexpr int IDC_FIND_NEXT_BTN = 301;
constexpr int IDC_REPLACE_ALL_BTN = 302;

LRESULT CALLBACK findDlgProc(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam) {
    auto* st = reinterpret_cast<FindDlgState*>(GetWindowLongPtrW(dlg, GWLP_USERDATA));
    switch (msg) {
    case WM_CREATE: {
        auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
        SetWindowLongPtrW(dlg, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(cs->lpCreateParams));
        return 0;
    }
    case WM_COMMAND:
        if (!st) break;
        if (LOWORD(wParam) == IDC_FIND_NEXT_BTN || LOWORD(wParam) == IDC_REPLACE_ALL_BTN) {
            int fLen = GetWindowTextLengthW(st->hFindBox);
            std::wstring query(static_cast<size_t>(fLen + 1), L'\0');
            GetWindowTextW(st->hFindBox, &query[0], fLen + 1);
            query.resize(static_cast<size_t>(fLen));

            std::wstring repl;
            if (st->hReplaceBox) {
                int rLen = GetWindowTextLengthW(st->hReplaceBox);
                repl.resize(static_cast<size_t>(rLen + 1), L'\0');
                GetWindowTextW(st->hReplaceBox, &repl[0], rLen + 1);
                repl.resize(static_cast<size_t>(rLen));
            }
            bool matchCase = (SendMessageW(st->hMatchCase, BM_GETCHECK, 0, 0) == BST_CHECKED);

            *st->pFindQuery = query;
            *st->pReplaceText = repl;
            *st->pMatchCase = matchCase;

            int textLen = GetWindowTextLengthW(st->hTargetEdit);
            std::wstring docText(static_cast<size_t>(textLen + 1), L'\0');
            GetWindowTextW(st->hTargetEdit, &docText[0], textLen + 1);
            docText.resize(static_cast<size_t>(textLen));

            if (LOWORD(wParam) == IDC_FIND_NEXT_BTN) {
                DWORD selStart = 0, selEnd = 0;
                SendMessageW(st->hTargetEdit, EM_GETSEL,
                             reinterpret_cast<WPARAM>(&selStart),
                             reinterpret_cast<LPARAM>(&selEnd));
                size_t foundPos = 0;
                if (DocumentState::findNext(docText, query, selEnd, matchCase, foundPos)) {
                    SendMessageW(st->hTargetEdit, EM_SETSEL,
                                 static_cast<WPARAM>(foundPos),
                                 static_cast<LPARAM>(foundPos + query.size()));
                    SendMessageW(st->hTargetEdit, EM_SCROLLCARET, 0, 0);
                } else {
                    MessageBoxW(dlg, L"Cannot find the requested text.", L"Find", MB_OK | MB_ICONINFORMATION);
                }
            } else {
                size_t replacedCount = DocumentState::replaceAll(docText, query, repl, matchCase);
                if (replacedCount > 0) {
                    SetWindowTextW(st->hTargetEdit, docText.c_str());
                    st->replacedAnything = true;
                }
                std::wstring info = L"Replaced " + std::to_wstring(replacedCount) + L" occurrence(s).";
                MessageBoxW(dlg, info.c_str(), L"Replace All", MB_OK | MB_ICONINFORMATION);
            }
            return 0;
        }
        if (LOWORD(wParam) == IDCANCEL) {
            st->closed = true;
            DestroyWindow(dlg);
            return 0;
        }
        break;
    case WM_CLOSE:
        if (st) st->closed = true;
        DestroyWindow(dlg);
        return 0;
    }
    return DefWindowProcW(dlg, msg, wParam, lParam);
}

} // namespace

MainWindow::MainWindow(HINSTANCE hInst,
                       DocumentState& doc,
                       OSFileManager& fm,
                       OSLogger& log,
                       AutoSaveWorker& autoSaveRef,
                       const std::wstring& appDirectory)
    : hInstance(hInst),
      appDir(appDirectory),
      docState(doc),
      fileManager(fm),
      logger(log),
      autoSave(autoSaveRef) {
    hDarkBrush = CreateSolidBrush(RGB(30, 30, 30));

    currentLogFont.lfHeight = -16;
    currentLogFont.lfWeight = FW_NORMAL;
    currentLogFont.lfCharSet = DEFAULT_CHARSET;
    lstrcpynW(currentLogFont.lfFaceName, L"Consolas", LF_FACESIZE);
    hEditorFont = CreateFontIndirectW(&currentLogFont);

    LOGFONTW logFont = currentLogFont;
    logFont.lfHeight = -13;
    hLogFont = CreateFontIndirectW(&logFont);
}

MainWindow::~MainWindow() {
    if (hAccel) DestroyAcceleratorTable(hAccel);
    if (hEditorFont) DeleteObject(hEditorFont);
    if (hLogFont) DeleteObject(hLogFont);
    if (hDarkBrush) DeleteObject(hDarkBrush);
}

bool MainWindow::create(int nCmdShow) {
    const wchar_t* className = L"MiniNotepadOSWindowClass";
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = MainWindow::staticWndProc;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.lpszClassName = className;

    if (!RegisterClassExW(&wc)) {
        return false;
    }

    createMenuBar();
    hwnd = CreateWindowExW(
        0,
        className,
        L"Untitled - Mini Notepad (OS Project)",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 960, 680,
        nullptr,
        hMenuBar,
        hInstance,
        this);

    if (!hwnd) {
        return false;
    }

    createControls();
    createAccelerators();
    loadRecentFiles();
    rebuildRecentMenu();
    layoutChildren();

    logger.setUiNotifyWindow(hwnd, WM_APP_NEW_LOG);
    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    updateTitleAndStatus();
    appendPendingLogEntries();
    checkStartupRecovery();
    return true;
}

void MainWindow::createMenuBar() {
    hMenuBar = CreateMenu();

    HMENU hFile = CreatePopupMenu();
    hRecentMenu = CreatePopupMenu();
    AppendMenuW(hFile, MF_STRING, IDM_FILE_NEW, L"&New\tCtrl+N");
    AppendMenuW(hFile, MF_STRING, IDM_FILE_OPEN, L"&Open...\tCtrl+O");
    AppendMenuW(hFile, MF_POPUP, reinterpret_cast<UINT_PTR>(hRecentMenu), L"&Recent Files");
    AppendMenuW(hFile, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(hFile, MF_STRING, IDM_FILE_SAVE, L"&Save\tCtrl+S");
    AppendMenuW(hFile, MF_STRING, IDM_FILE_SAVEAS, L"Save &As...\tCtrl+Shift+S");
    AppendMenuW(hFile, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(hFile, MF_STRING, IDM_FILE_EXIT, L"E&xit\tAlt+F4");

    HMENU hEditMenu = CreatePopupMenu();
    AppendMenuW(hEditMenu, MF_STRING, IDM_EDIT_UNDO, L"&Undo\tCtrl+Z");
    AppendMenuW(hEditMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(hEditMenu, MF_STRING, IDM_EDIT_CUT, L"Cu&t\tCtrl+X");
    AppendMenuW(hEditMenu, MF_STRING, IDM_EDIT_COPY, L"&Copy\tCtrl+C");
    AppendMenuW(hEditMenu, MF_STRING, IDM_EDIT_PASTE, L"&Paste\tCtrl+V");
    AppendMenuW(hEditMenu, MF_STRING, IDM_EDIT_DELETE, L"&Delete\tDel");
    AppendMenuW(hEditMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(hEditMenu, MF_STRING, IDM_EDIT_SELECTALL, L"Select &All\tCtrl+A");
    AppendMenuW(hEditMenu, MF_STRING, IDM_EDIT_FIND, L"&Find...\tCtrl+F");
    AppendMenuW(hEditMenu, MF_STRING, IDM_EDIT_REPLACE, L"&Replace...\tCtrl+H");

    HMENU hOps = CreatePopupMenu();
    AppendMenuW(hOps, MF_STRING, IDM_OPS_DELETE, L"&Delete a File...");
    AppendMenuW(hOps, MF_STRING, IDM_OPS_RENAME, L"&Rename a File...");
    AppendMenuW(hOps, MF_STRING, IDM_OPS_COPY, L"&Copy a File...");
    AppendMenuW(hOps, MF_STRING, IDM_OPS_MOVE, L"&Move a File...");
    AppendMenuW(hOps, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(hOps, MF_STRING, IDM_OPS_INFO, L"File &Properties / Info...");
    AppendMenuW(hOps, MF_STRING, IDM_OPS_TOGGLE_RO, L"Toggle &Read-Only Attribute...");
    AppendMenuW(hOps, MF_STRING, IDM_OPS_TOGGLE_LOCK, L"Toggle File &Lock on Open File");

    HMENU hTools = CreatePopupMenu();
    AppendMenuW(hTools, MF_STRING | MF_CHECKED, IDM_TOOLS_AUTOSAVE, L"&Auto-Save Enabled (15s)");
    AppendMenuW(hTools, MF_STRING | MF_CHECKED, IDM_TOOLS_BACKUP, L"Create &Backup (.bak) on Save");
    AppendMenuW(hTools, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(hTools, MF_STRING, IDM_TOOLS_OPEN_LOG, L"Open OS &Log File (notepad_os.log)");

    HMENU hView = CreatePopupMenu();
    AppendMenuW(hView, MF_STRING, IDM_VIEW_FONT, L"&Font && Text Color...");
    AppendMenuW(hView, MF_STRING, IDM_VIEW_DARKMODE, L"&Dark Mode");
    AppendMenuW(hView, MF_STRING | MF_CHECKED, IDM_VIEW_LOGPANEL, L"Show Live OS &Log Panel");

    HMENU hHelp = CreatePopupMenu();
    AppendMenuW(hHelp, MF_STRING, IDM_HELP_OS_CONCEPTS, L"&OS Services Used");
    AppendMenuW(hHelp, MF_STRING, IDM_HELP_ABOUT, L"&About");

    AppendMenuW(hMenuBar, MF_POPUP, reinterpret_cast<UINT_PTR>(hFile), L"&File");
    AppendMenuW(hMenuBar, MF_POPUP, reinterpret_cast<UINT_PTR>(hEditMenu), L"&Edit");
    AppendMenuW(hMenuBar, MF_POPUP, reinterpret_cast<UINT_PTR>(hOps), L"File &Ops");
    AppendMenuW(hMenuBar, MF_POPUP, reinterpret_cast<UINT_PTR>(hTools), L"&Tools");
    AppendMenuW(hMenuBar, MF_POPUP, reinterpret_cast<UINT_PTR>(hView), L"&View");
    AppendMenuW(hMenuBar, MF_POPUP, reinterpret_cast<UINT_PTR>(hHelp), L"&Help");
}

void MainWindow::createControls() {
    hEdit = CreateWindowExW(
        WS_EX_CLIENTEDGE, L"EDIT", L"",
        WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL |
            ES_MULTILINE | ES_AUTOVSCROLL | ES_AUTOHSCROLL | ES_NOHIDESEL,
        0, 0, 100, 100,
        hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_MAIN_EDIT)),
        hInstance, nullptr);
    SendMessageW(hEdit, WM_SETFONT, reinterpret_cast<WPARAM>(hEditorFont), TRUE);
    SendMessageW(hEdit, EM_SETLIMITTEXT, 0, 0); // Allow large text beyond default 32KB

    hLogEdit = CreateWindowExW(
        WS_EX_CLIENTEDGE, L"EDIT", L"",
        WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL |
            ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY,
        0, 0, 100, 100,
        hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_LOG_EDIT)),
        hInstance, nullptr);
    SendMessageW(hLogEdit, WM_SETFONT, reinterpret_cast<WPARAM>(hLogFont), TRUE);

    hStatusBar = CreateWindowExW(
        0, STATUSCLASSNAMEW, nullptr,
        WS_CHILD | WS_VISIBLE | SBARS_SIZEGRIP,
        0, 0, 0, 0,
        hwnd, reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_STATUSBAR)),
        hInstance, nullptr);
}

void MainWindow::createAccelerators() {
    ACCEL accels[] = {
        {static_cast<BYTE>(FVIRTKEY | FCONTROL), 'N', IDM_FILE_NEW},
        {static_cast<BYTE>(FVIRTKEY | FCONTROL), 'O', IDM_FILE_OPEN},
        {static_cast<BYTE>(FVIRTKEY | FCONTROL), 'S', IDM_FILE_SAVE},
        {static_cast<BYTE>(FVIRTKEY | FCONTROL | FSHIFT), 'S', IDM_FILE_SAVEAS},
        {static_cast<BYTE>(FVIRTKEY | FCONTROL), 'F', IDM_EDIT_FIND},
        {static_cast<BYTE>(FVIRTKEY | FCONTROL), 'H', IDM_EDIT_REPLACE},
        {static_cast<BYTE>(FVIRTKEY | FCONTROL), 'A', IDM_EDIT_SELECTALL}
    };
    hAccel = CreateAcceleratorTableW(accels, static_cast<int>(sizeof(accels) / sizeof(accels[0])));
}

void MainWindow::layoutChildren() {
    if (!hwnd || !hEdit || !hStatusBar || !hLogEdit) {
        return;
    }
    SendMessageW(hStatusBar, WM_SIZE, 0, 0);

    RECT rcClient{};
    GetClientRect(hwnd, &rcClient);
    RECT rcStatus{};
    GetWindowRect(hStatusBar, &rcStatus);

    int statusH = rcStatus.bottom - rcStatus.top;
    int width = rcClient.right - rcClient.left;
    int availH = (rcClient.bottom - rcClient.top) - statusH;
    if (availH < 100) availH = 100;

    int logH = logPanelVisible ? 125 : 0;
    int editH = availH - logH;

    MoveWindow(hEdit, 0, 0, width, editH, TRUE);
    if (logPanelVisible) {
        ShowWindow(hLogEdit, SW_SHOW);
        MoveWindow(hLogEdit, 0, editH, width, logH, TRUE);
    } else {
        ShowWindow(hLogEdit, SW_HIDE);
    }

    int parts[4] = {
        width * 20 / 100,
        width * 50 / 100,
        width * 75 / 100,
        -1
    };
    SendMessageW(hStatusBar, SB_SETPARTS, 4, reinterpret_cast<LPARAM>(parts));
}

LRESULT CALLBACK MainWindow::staticWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    MainWindow* self = nullptr;
    if (msg == WM_NCCREATE) {
        auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
        self = reinterpret_cast<MainWindow*>(cs->lpCreateParams);
        self->hwnd = hWnd;
        SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(self));
    } else {
        self = reinterpret_cast<MainWindow*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));
    }

    if (self) {
        return self->handleMessage(msg, wParam, lParam);
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

LRESULT MainWindow::handleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_SIZE:
        layoutChildren();
        return 0;

    case WM_SETFOCUS:
        if (hEdit) SetFocus(hEdit);
        return 0;

    case WM_APP_NEW_LOG:
        appendPendingLogEntries();
        return 0;

    case WM_APP_AUTOSAVE_DONE:
        updateTitleAndStatus(L"Auto-Saved");
        return 0;

    case WM_CTLCOLOREDIT: {
        HDC hdc = reinterpret_cast<HDC>(wParam);
        HWND ctrl = reinterpret_cast<HWND>(lParam);
        if (ctrl == hEdit || ctrl == hLogEdit) {
            if (darkMode) {
                SetTextColor(hdc, RGB(230, 230, 230));
                SetBkColor(hdc, RGB(30, 30, 30));
                return reinterpret_cast<LRESULT>(hDarkBrush);
            }
            if (ctrl == hEdit) {
                SetTextColor(hdc, textColor);
                SetBkColor(hdc, RGB(255, 255, 255));
                return reinterpret_cast<LRESULT>(GetStockObject(WHITE_BRUSH));
            }
        }
        break;
    }

    case WM_COMMAND: {
        WORD id = LOWORD(wParam);
        WORD code = HIWORD(wParam);

        if (id == IDC_MAIN_EDIT && code == EN_CHANGE && !isProgrammaticEdit) {
            syncDocumentFromEdit();
            updateTitleAndStatus();
            return 0;
        }

        if (id >= IDM_RECENT_BASE && id < IDM_RECENT_BASE + 5) {
            size_t idx = static_cast<size_t>(id - IDM_RECENT_BASE);
            if (idx < recentFiles.size() && confirmDiscardIfDirty()) {
                actionOpenFile(recentFiles[idx]);
            }
            return 0;
        }

        switch (id) {
        case IDM_FILE_NEW: actionNewFile(); return 0;
        case IDM_FILE_OPEN: actionOpenFile(); return 0;
        case IDM_FILE_SAVE: actionSaveFile(); return 0;
        case IDM_FILE_SAVEAS: actionSaveAsFile(); return 0;
        case IDM_FILE_EXIT: PostMessageW(hwnd, WM_CLOSE, 0, 0); return 0;

        case IDM_EDIT_UNDO: SendMessageW(hEdit, EM_UNDO, 0, 0); return 0;
        case IDM_EDIT_CUT: SendMessageW(hEdit, WM_CUT, 0, 0); return 0;
        case IDM_EDIT_COPY: SendMessageW(hEdit, WM_COPY, 0, 0); return 0;
        case IDM_EDIT_PASTE: SendMessageW(hEdit, WM_PASTE, 0, 0); return 0;
        case IDM_EDIT_DELETE: SendMessageW(hEdit, WM_CLEAR, 0, 0); return 0;
        case IDM_EDIT_SELECTALL:
            SendMessageW(hEdit, EM_SETSEL, 0, -1);
            updateTitleAndStatus();
            return 0;
        case IDM_EDIT_FIND: actionFindReplace(false); return 0;
        case IDM_EDIT_REPLACE: actionFindReplace(true); return 0;

        case IDM_OPS_DELETE: actionDeleteFile(); return 0;
        case IDM_OPS_RENAME: actionRenameFile(); return 0;
        case IDM_OPS_COPY: actionCopyFile(); return 0;
        case IDM_OPS_MOVE: actionMoveFile(); return 0;
        case IDM_OPS_INFO: actionShowFileInfo(); return 0;
        case IDM_OPS_TOGGLE_RO: actionToggleReadOnly(); return 0;
        case IDM_OPS_TOGGLE_LOCK: actionToggleFileLock(); return 0;

        case IDM_TOOLS_AUTOSAVE: actionToggleAutoSave(); return 0;
        case IDM_TOOLS_BACKUP: actionToggleBackup(); return 0;
        case IDM_TOOLS_OPEN_LOG: actionOpenLogFile(); return 0;

        case IDM_VIEW_FONT: actionChooseFont(); return 0;
        case IDM_VIEW_DARKMODE: actionToggleDarkMode(); return 0;
        case IDM_VIEW_LOGPANEL: actionToggleLogPanel(); return 0;

        case IDM_HELP_OS_CONCEPTS:
            MessageBoxW(
                hwnd,
                L"OS Services Demonstrated in Mini Notepad:\n\n"
                L"1. File Management: CreateFileW, ReadFile, WriteFile, CloseHandle\n"
                L"2. Directory/File Ops: DeleteFileW, MoveFileExW, CopyFileW\n"
                L"3. Attributes & Permissions: GetFileAttributesW, SetFileAttributesW\n"
                L"4. File Locking: dwShareMode (FILE_SHARE_READ) + LockFileEx/UnlockFileEx\n"
                L"5. Error Handling: GetLastError() + FormatMessageW()\n"
                L"6. Background Thread: Auto-Save using std::thread + std::mutex + condition_variable\n"
                L"7. OS Clipboard & Dialogs: WM_CUT/COPY/PASTE, GetOpenFileNameW, GetSaveFileNameW",
                L"OS Services Used",
                MB_OK | MB_ICONINFORMATION);
            return 0;

        case IDM_HELP_ABOUT:
            MessageBoxW(
                hwnd,
                L"Mini Notepad / Text Editor (Operating Systems Project)\n"
                L"Sana'a University - Faculty of Computer & IT - IT Department\n"
                L"Second Semester 2026\n\n"
                L"Built in C++17 with Native Win32 OS APIs.",
                L"About Mini Notepad",
                MB_OK | MB_ICONINFORMATION);
            return 0;
        }
        break;
    }

    case WM_CLOSE:
        if (!confirmDiscardIfDirty()) {
            return 0; // User clicked Cancel or Save failed
        }
        autoSave.stop();
        {
            HANDLE lockH = docState.takeLockHandle();
            fileManager.releaseLock(lockH);
        }
        saveRecentFiles();
        logger.setUiNotifyWindow(nullptr, 0);
        DestroyWindow(hwnd);
        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

std::wstring MainWindow::getEditTextWide() const {
    int len = GetWindowTextLengthW(hEdit);
    std::wstring buf(static_cast<size_t>(len + 1), L'\0');
    GetWindowTextW(hEdit, &buf[0], len + 1);
    buf.resize(static_cast<size_t>(len));
    return buf;
}

void MainWindow::setEditTextSafely(const std::wstring& text) {
    isProgrammaticEdit = true;
    SetWindowTextW(hEdit, text.c_str());
    isProgrammaticEdit = false;
}

void MainWindow::syncDocumentFromEdit() {
    docState.updateContentFromUI(StringUtils::wideToUtf8(getEditTextWide()));
}

void MainWindow::updateTitleAndStatus(const std::wstring& autoSaveBadge) {
    SetWindowTextW(hwnd, docState.getDisplayTitle().c_str());

    std::wstring text = getEditTextWide();
    DWORD selStart = 0, selEnd = 0;
    SendMessageW(hEdit, EM_GETSEL,
                 reinterpret_cast<WPARAM>(&selStart),
                 reinterpret_cast<LPARAM>(&selEnd));
    TextStats st = DocumentState::computeStats(text, selEnd);

    std::wstring part0 = L"Ln " + std::to_wstring(st.currentLine) +
                         L", Col " + std::to_wstring(st.currentColumn);
    std::wstring part1 = L"Words: " + std::to_wstring(st.words) +
                         L" | Chars: " + std::to_wstring(st.characters) +
                         L" | Lines: " + std::to_wstring(st.lines);
    std::wstring part2 = docState.isDirty() ? L"Modified*" : L"Saved";
    if (!autoSaveBadge.empty()) {
        part2 += L" (" + autoSaveBadge + L")";
    }
    std::wstring part3 = docState.isReadOnly() ? L"[Read-Only]" : L"[Writable]";
    if (docState.getLockHandle() != INVALID_HANDLE_VALUE) {
        part3 += L" [Locked]";
    }

    SendMessageW(hStatusBar, SB_SETTEXTW, 0, reinterpret_cast<LPARAM>(part0.c_str()));
    SendMessageW(hStatusBar, SB_SETTEXTW, 1, reinterpret_cast<LPARAM>(part1.c_str()));
    SendMessageW(hStatusBar, SB_SETTEXTW, 2, reinterpret_cast<LPARAM>(part2.c_str()));
    SendMessageW(hStatusBar, SB_SETTEXTW, 3, reinterpret_cast<LPARAM>(part3.c_str()));
}

void MainWindow::appendPendingLogEntries() {
    std::vector<LogEntry> entries = logger.consumePendingUiEntries();
    if (entries.empty() || !hLogEdit) {
        return;
    }
    std::wstring chunk;
    for (const auto& e : entries) {
        chunk += OSLogger::formatEntryLine(e) + L"\r\n";
    }
    int len = GetWindowTextLengthW(hLogEdit);
    if (len > 30000) {
        SetWindowTextW(hLogEdit, L"");
        len = 0;
    }
    SendMessageW(hLogEdit, EM_SETSEL, len, len);
    SendMessageW(hLogEdit, EM_REPLACESEL, FALSE, reinterpret_cast<LPARAM>(chunk.c_str()));
}

bool MainWindow::confirmDiscardIfDirty() {
    if (!docState.isDirty()) {
        return true;
    }
    int choice = MessageBoxW(
        hwnd,
        L"توجد تعديلات لم يتم حفظها. هل تريد حفظ الملف قبل الإغلاق؟\n\n"
        L"Unsaved changes exist. Do you want to save your changes first?",
        L"Unsaved Changes",
        MB_YESNOCANCEL | MB_ICONWARNING);

    if (choice == IDCANCEL) {
        return false;
    }
    if (choice == IDYES) {
        return actionSaveFile();
    }
    return true;
}

void MainWindow::actionNewFile() {
    if (!confirmDiscardIfDirty()) {
        return;
    }
    HANDLE lockH = docState.takeLockHandle();
    fileManager.releaseLock(lockH);

    docState.resetToNew();
    setEditTextSafely(L"");
    updateTitleAndStatus();
    logger.log(L"INFO", L"NewDocument", L"Created new untitled document.");
}

void MainWindow::actionOpenFile(const std::wstring& preselectedPath) {
    if (preselectedPath.empty() && !confirmDiscardIfDirty()) {
        return;
    }

    std::wstring chosenPath = preselectedPath;
    if (chosenPath.empty()) {
        if (!pickOpenPath(chosenPath, L"Open Text File")) {
            return;
        }
    }

    std::string utf8;
    bool isRO = false;
    OperationResult res = fileManager.readTextFile(chosenPath, utf8, isRO);
    if (!res.success) {
        MessageBoxW(hwnd, res.message.c_str(), res.apiName.c_str(), MB_OK | MB_ICONERROR);
        return;
    }

    HANDLE oldLock = docState.takeLockHandle();
    fileManager.releaseLock(oldLock);

    std::wstring wide = StringUtils::normalizeToCRLF(StringUtils::utf8ToWide(utf8));
    docState.setLoadedDocument(chosenPath, StringUtils::wideToUtf8(wide), isRO);
    setEditTextSafely(wide);

    if (fileLockEnabled) {
        HANDLE newLock = INVALID_HANDLE_VALUE;
        OperationResult lockRes = fileManager.acquireLock(chosenPath, newLock);
        if (lockRes.success) {
            docState.setLockHandle(newLock);
        }
    }

    addRecentFile(chosenPath);
    updateTitleAndStatus();

    if (isRO) {
        MessageBoxW(
            hwnd,
            L"This file has the READ-ONLY attribute.\nYou can view it, or use 'Save As' to save a copy.",
            L"Read-Only File Opened",
            MB_OK | MB_ICONINFORMATION);
    }
}

bool MainWindow::actionSaveFile() {
    std::wstring path = docState.getCurrentPath();
    if (path.empty()) {
        return actionSaveAsFile();
    }

    if (docState.isReadOnly()) {
        int ch = MessageBoxW(
            hwnd,
            L"This file is Read-Only and cannot be overwritten directly.\n"
            L"Do you want to use 'Save As' to save to a new file?",
            L"Read-Only Protection",
            MB_YESNO | MB_ICONWARNING);
        if (ch == IDYES) {
            return actionSaveAsFile();
        }
        return false;
    }

    // Release our own lock temporarily so CreateFileW(GENERIC_WRITE) can open the file
    HANDLE lockH = docState.takeLockHandle();
    bool hadLock = (lockH != INVALID_HANDLE_VALUE);
    if (hadLock) {
        fileManager.releaseLock(lockH);
    }

    std::string utf8 = StringUtils::wideToUtf8(getEditTextWide());
    OperationResult res = fileManager.writeTextFile(path, utf8, backupEnabled);

    if (hadLock || fileLockEnabled) {
        HANDLE reLock = INVALID_HANDLE_VALUE;
        if (fileManager.acquireLock(path, reLock).success) {
            docState.setLockHandle(reLock);
        }
    }

    if (!res.success) {
        MessageBoxW(hwnd, res.message.c_str(), res.apiName.c_str(), MB_OK | MB_ICONERROR);
        return false;
    }

    docState.markSaved(path, false);
    cleanupAutoSaveRecoveryFile(path);
    updateTitleAndStatus();
    return true;
}

bool MainWindow::actionSaveAsFile() {
    std::wstring current = docState.getCurrentPath();
    std::wstring defName = current.empty() ? L"untitled.txt" : StringUtils::getFileNamePart(current);

    std::wstring targetPath;
    if (!pickSavePath(targetPath, L"Save File As", defName)) {
        return false;
    }

    targetPath = StringUtils::ensureTxtExtension(targetPath);

    HANDLE oldLock = docState.takeLockHandle();
    fileManager.releaseLock(oldLock);

    std::string utf8 = StringUtils::wideToUtf8(getEditTextWide());
    OperationResult res = fileManager.writeTextFile(targetPath, utf8, backupEnabled);
    if (!res.success) {
        MessageBoxW(hwnd, res.message.c_str(), res.apiName.c_str(), MB_OK | MB_ICONERROR);
        return false;
    }

    docState.markSaved(targetPath, false);
    cleanupAutoSaveRecoveryFile(targetPath);
    addRecentFile(targetPath);

    if (fileLockEnabled) {
        HANDLE newLock = INVALID_HANDLE_VALUE;
        if (fileManager.acquireLock(targetPath, newLock).success) {
            docState.setLockHandle(newLock);
        }
    }

    updateTitleAndStatus();
    return true;
}

void MainWindow::actionDeleteFile() {
    std::wstring target;
    if (!pickOpenPath(target, L"Select File to Delete")) {
        return;
    }

    std::wstring prompt = L"Are you sure you want to permanently delete:\n\n" + target;
    if (MessageBoxW(hwnd, prompt.c_str(), L"Confirm Permanent Delete",
                    MB_YESNO | MB_ICONWARNING) != IDYES) {
        return;
    }

    bool deletingActive = (target == docState.getCurrentPath());
    if (deletingActive) {
        HANDLE lockH = docState.takeLockHandle();
        fileManager.releaseLock(lockH);
    }

    OperationResult res = fileManager.deleteFile(target);
    if (!res.success) {
        MessageBoxW(hwnd, res.message.c_str(), res.apiName.c_str(), MB_OK | MB_ICONERROR);
        return;
    }

    if (deletingActive) {
        docState.resetToNew();
        setEditTextSafely(L"");
        updateTitleAndStatus();
    }
    MessageBoxW(hwnd, res.message.c_str(), L"Delete File", MB_OK | MB_ICONINFORMATION);
}

void MainWindow::actionRenameFile() {
    std::wstring target;
    if (!pickOpenPath(target, L"Select File to Rename")) {
        return;
    }

    std::wstring oldName = StringUtils::getFileNamePart(target);
    std::wstring newName;
    if (!showInputDialog(hwnd, hInstance, L"Rename File",
                         L"Enter the new filename (without folder path):",
                         oldName, newName)) {
        return;
    }

    bool renamingActive = (target == docState.getCurrentPath());
    if (renamingActive) {
        HANDLE lockH = docState.takeLockHandle();
        fileManager.releaseLock(lockH);
    }

    std::wstring newPath;
    OperationResult res = fileManager.renameFile(target, newName, newPath);
    if (!res.success) {
        MessageBoxW(hwnd, res.message.c_str(), res.apiName.c_str(), MB_OK | MB_ICONERROR);
        return;
    }

    if (renamingActive) {
        docState.setCurrentPath(newPath);
        if (fileLockEnabled) {
            HANDLE newLock = INVALID_HANDLE_VALUE;
            if (fileManager.acquireLock(newPath, newLock).success) {
                docState.setLockHandle(newLock);
            }
        }
        updateTitleAndStatus();
    }
    addRecentFile(newPath);
    MessageBoxW(hwnd, res.message.c_str(), L"Rename File", MB_OK | MB_ICONINFORMATION);
}

void MainWindow::actionCopyFile() {
    std::wstring src, dst;
    if (!pickOpenPath(src, L"Select Source File to Copy")) return;
    if (!pickSavePath(dst, L"Select Copy Destination", StringUtils::getFileNamePart(src))) return;

    // pickSavePath already displays an overwrite confirmation prompt if dst exists
    OperationResult res = fileManager.copyFile(src, dst, true);
    MessageBoxW(hwnd, res.message.c_str(), L"Copy File",
                MB_OK | (res.success ? MB_ICONINFORMATION : MB_ICONERROR));
}

void MainWindow::actionMoveFile() {
    std::wstring src, dst;
    if (!pickOpenPath(src, L"Select Source File to Move")) return;
    if (!pickSavePath(dst, L"Select New Location / Filename", StringUtils::getFileNamePart(src))) return;

    bool movingActive = (src == docState.getCurrentPath());
    if (movingActive) {
        HANDLE lockH = docState.takeLockHandle();
        fileManager.releaseLock(lockH);
    }

    // pickSavePath already confirmed overwrite if dst exists
    OperationResult res = fileManager.moveFile(src, dst, true);
    if (res.success && movingActive) {
        docState.setCurrentPath(dst);
        updateTitleAndStatus();
    }
    MessageBoxW(hwnd, res.message.c_str(), L"Move File",
                MB_OK | (res.success ? MB_ICONINFORMATION : MB_ICONERROR));
}

void MainWindow::actionShowFileInfo() {
    std::wstring path = docState.getCurrentPath();
    if (path.empty()) {
        if (!pickOpenPath(path, L"Select File to Inspect")) {
            return;
        }
    }

    FileMetadata meta = fileManager.getFileInfo(path);
    if (!meta.exists) {
        MessageBoxW(hwnd, L"Could not retrieve file properties.", L"File Info", MB_OK | MB_ICONERROR);
        return;
    }

    std::wostringstream oss;
    oss << L"File Name:       " << meta.fileName << L"\n"
        << L"Full Path:       " << meta.fullPath << L"\n"
        << L"Extension/Type:  " << meta.extension << L"\n"
        << L"File Size:       " << meta.sizeBytes << L" bytes\n"
        << L"Last Modified:   " << (meta.lastModified.empty() ? L"N/A" : meta.lastModified) << L"\n"
        << L"Permission Mode: " << (meta.isReadOnly ? L"Read-Only" : L"Writable");

    MessageBoxW(hwnd, oss.str().c_str(), L"File Properties / Info", MB_OK | MB_ICONINFORMATION);
}

void MainWindow::actionToggleReadOnly() {
    std::wstring path = docState.getCurrentPath();
    if (path.empty()) {
        if (!pickOpenPath(path, L"Select File to Toggle Read-Only")) {
            return;
        }
    }

    FileMetadata meta = fileManager.getFileInfo(path);
    if (!meta.exists) {
        MessageBoxW(hwnd, L"File not found.", L"Toggle Read-Only", MB_OK | MB_ICONERROR);
        return;
    }

    OperationResult res = fileManager.setReadOnly(path, !meta.isReadOnly);
    if (res.success && path == docState.getCurrentPath()) {
        docState.setReadOnlyFlag(!meta.isReadOnly);
        updateTitleAndStatus();
    }
    MessageBoxW(hwnd, res.message.c_str(), L"Permissions",
                MB_OK | (res.success ? MB_ICONINFORMATION : MB_ICONERROR));
}

void MainWindow::actionToggleFileLock() {
    std::wstring path = docState.getCurrentPath();
    if (path.empty()) {
        MessageBoxW(hwnd, L"Save or open a file first to test OS File Locking.",
                    L"File Lock", MB_OK | MB_ICONINFORMATION);
        return;
    }

    if (docState.getLockHandle() != INVALID_HANDLE_VALUE) {
        HANDLE h = docState.takeLockHandle();
        OperationResult res = fileManager.releaseLock(h);
        fileLockEnabled = false;
        updateTitleAndStatus();
        MessageBoxW(hwnd, res.message.c_str(), L"File Lock", MB_OK | MB_ICONINFORMATION);
    } else {
        HANDLE h = INVALID_HANDLE_VALUE;
        OperationResult res = fileManager.acquireLock(path, h);
        if (res.success) {
            docState.setLockHandle(h);
            fileLockEnabled = true;
            updateTitleAndStatus();
        }
        MessageBoxW(hwnd, res.message.c_str(), L"File Lock",
                    MB_OK | (res.success ? MB_ICONINFORMATION : MB_ICONERROR));
    }
}

void MainWindow::actionFindReplace(bool showReplace) {
    static bool registered = false;
    const wchar_t* clsName = L"MiniNotepadFindDlgClass";
    if (!registered) {
        WNDCLASSW wc{};
        wc.lpfnWndProc = findDlgProc;
        wc.hInstance = hInstance;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);
        wc.lpszClassName = clsName;
        RegisterClassW(&wc);
        registered = true;
    }

    FindDlgState st;
    st.hTargetEdit = hEdit;
    st.pFindQuery = &lastFindQuery;
    st.pReplaceText = &lastReplaceText;
    st.pMatchCase = &lastMatchCase;

    int dlgH = showReplace ? 195 : 150;
    HWND dlg = CreateWindowExW(
        WS_EX_DLGMODALFRAME, clsName,
        showReplace ? L"Find & Replace" : L"Find",
        WS_POPUP | WS_CAPTION | WS_SYSMENU,
        CW_USEDEFAULT, CW_USEDEFAULT, 430, dlgH,
        hwnd, nullptr, hInstance, &st);
    if (!dlg) return;

    RECT rc{};
    GetWindowRect(hwnd, &rc);
    SetWindowPos(dlg, nullptr, rc.left + 120, rc.top + 120, 0, 0, SWP_NOSIZE | SWP_NOZORDER);

    HFONT f = reinterpret_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
    HWND l1 = CreateWindowExW(0, L"STATIC", L"Find what:", WS_CHILD | WS_VISIBLE, 12, 16, 85, 22, dlg, nullptr, hInstance, nullptr);
    st.hFindBox = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", lastFindQuery.c_str(), WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL, 100, 14, 200, 24, dlg, nullptr, hInstance, nullptr);
    HWND bFind = CreateWindowExW(0, L"BUTTON", L"Find Next", WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON, 310, 13, 95, 26, dlg, reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_FIND_NEXT_BTN)), hInstance, nullptr);

    SendMessageW(l1, WM_SETFONT, reinterpret_cast<WPARAM>(f), TRUE);
    SendMessageW(st.hFindBox, WM_SETFONT, reinterpret_cast<WPARAM>(f), TRUE);
    SendMessageW(bFind, WM_SETFONT, reinterpret_cast<WPARAM>(f), TRUE);

    int yNext = 48;
    if (showReplace) {
        HWND l2 = CreateWindowExW(0, L"STATIC", L"Replace with:", WS_CHILD | WS_VISIBLE, 12, 50, 85, 22, dlg, nullptr, hInstance, nullptr);
        st.hReplaceBox = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", lastReplaceText.c_str(), WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL, 100, 48, 200, 24, dlg, nullptr, hInstance, nullptr);
        HWND bRepl = CreateWindowExW(0, L"BUTTON", L"Replace All", WS_CHILD | WS_VISIBLE, 310, 47, 95, 26, dlg, reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_REPLACE_ALL_BTN)), hInstance, nullptr);
        SendMessageW(l2, WM_SETFONT, reinterpret_cast<WPARAM>(f), TRUE);
        SendMessageW(st.hReplaceBox, WM_SETFONT, reinterpret_cast<WPARAM>(f), TRUE);
        SendMessageW(bRepl, WM_SETFONT, reinterpret_cast<WPARAM>(f), TRUE);
        yNext = 84;
    }

    st.hMatchCase = CreateWindowExW(0, L"BUTTON", L"Match case", WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX, 100, yNext, 120, 22, dlg, nullptr, hInstance, nullptr);
    SendMessageW(st.hMatchCase, WM_SETFONT, reinterpret_cast<WPARAM>(f), TRUE);
    if (lastMatchCase) SendMessageW(st.hMatchCase, BM_SETCHECK, BST_CHECKED, 0);

    HWND bClose = CreateWindowExW(0, L"BUTTON", L"Close", WS_CHILD | WS_VISIBLE, 310, yNext, 95, 26, dlg, reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDCANCEL)), hInstance, nullptr);
    SendMessageW(bClose, WM_SETFONT, reinterpret_cast<WPARAM>(f), TRUE);

    EnableWindow(hwnd, FALSE);
    ShowWindow(dlg, SW_SHOW);
    SetFocus(st.hFindBox);

    MSG msg{};
    while (!st.closed && GetMessageW(&msg, nullptr, 0, 0)) {
        if (msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE) {
            SendMessageW(dlg, WM_COMMAND, IDCANCEL, 0);
            continue;
        }
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    EnableWindow(hwnd, TRUE);
    SetForegroundWindow(hwnd);
    if (st.replacedAnything) {
        syncDocumentFromEdit();
        updateTitleAndStatus();
    }
}

void MainWindow::actionChooseFont() {
    CHOOSEFONTW cf{};
    cf.lStructSize = sizeof(cf);
    cf.hwndOwner = hwnd;
    cf.lpLogFont = &currentLogFont;
    cf.rgbColors = textColor;
    cf.Flags = CF_SCREENFONTS | CF_INITTOLOGFONTSTRUCT | CF_EFFECTS;

    if (ChooseFontW(&cf)) {
        HFONT newFont = CreateFontIndirectW(&currentLogFont);
        if (newFont) {
            SendMessageW(hEdit, WM_SETFONT, reinterpret_cast<WPARAM>(newFont), TRUE);
            if (hEditorFont) DeleteObject(hEditorFont);
            hEditorFont = newFont;
        }
        textColor = cf.rgbColors;
        InvalidateRect(hEdit, nullptr, TRUE);
    }
}

void MainWindow::actionToggleDarkMode() {
    darkMode = !darkMode;
    CheckMenuItem(hMenuBar, IDM_VIEW_DARKMODE,
                  MF_BYCOMMAND | (darkMode ? MF_CHECKED : MF_UNCHECKED));
    InvalidateRect(hEdit, nullptr, TRUE);
    InvalidateRect(hLogEdit, nullptr, TRUE);
}

void MainWindow::actionToggleLogPanel() {
    logPanelVisible = !logPanelVisible;
    CheckMenuItem(hMenuBar, IDM_VIEW_LOGPANEL,
                  MF_BYCOMMAND | (logPanelVisible ? MF_CHECKED : MF_UNCHECKED));
    layoutChildren();
}

void MainWindow::actionToggleAutoSave() {
    bool next = !autoSave.isEnabled();
    autoSave.setEnabled(next);
    CheckMenuItem(hMenuBar, IDM_TOOLS_AUTOSAVE,
                  MF_BYCOMMAND | (next ? MF_CHECKED : MF_UNCHECKED));
}

void MainWindow::actionToggleBackup() {
    backupEnabled = !backupEnabled;
    CheckMenuItem(hMenuBar, IDM_TOOLS_BACKUP,
                  MF_BYCOMMAND | (backupEnabled ? MF_CHECKED : MF_UNCHECKED));
}

void MainWindow::actionOpenLogFile() {
    if (!confirmDiscardIfDirty()) return;
    actionOpenFile(logger.getLogFilePath());
}

void MainWindow::checkStartupRecovery() {
    std::wstring recPath = appDir + L"\\autosave_untitled.tmp";
    if (GetFileAttributesW(recPath.c_str()) != INVALID_FILE_ATTRIBUTES) {
        int ans = MessageBoxW(
            hwnd,
            L"An untitled auto-save recovery file was found from a previous session.\n"
            L"Do you want to recover it now?",
            L"Auto-Save Recovery",
            MB_YESNO | MB_ICONQUESTION);
        if (ans == IDYES) {
            std::string utf8;
            bool ro = false;
            if (fileManager.readTextFile(recPath, utf8, ro).success) {
                std::wstring wide = StringUtils::normalizeToCRLF(StringUtils::utf8ToWide(utf8));
                setEditTextSafely(wide);
                syncDocumentFromEdit();
                updateTitleAndStatus(L"Recovered");
            }
        }
        DeleteFileW(recPath.c_str());
    }
}

void MainWindow::cleanupAutoSaveRecoveryFile(const std::wstring& docPath) {
    std::wstring sidecar = docPath + L".autosave";
    if (GetFileAttributesW(sidecar.c_str()) != INVALID_FILE_ATTRIBUTES) {
        DeleteFileW(sidecar.c_str());
    }
    std::wstring untitledTmp = appDir + L"\\autosave_untitled.tmp";
    if (GetFileAttributesW(untitledTmp.c_str()) != INVALID_FILE_ATTRIBUTES) {
        DeleteFileW(untitledTmp.c_str());
    }
}

void MainWindow::loadRecentFiles() {
    recentFiles.clear();
    std::wstring cfgPath = appDir + L"\\recent_files.cfg";
    if (GetFileAttributesW(cfgPath.c_str()) == INVALID_FILE_ATTRIBUTES) {
        return;
    }
    std::string utf8;
    bool ro = false;
    if (!fileManager.readTextFile(cfgPath, utf8, ro).success) {
        return;
    }
    std::wstringstream ss(StringUtils::utf8ToWide(utf8));
    std::wstring line;
    while (std::getline(ss, line)) {
        line = StringUtils::trim(line);
        if (!line.empty() && recentFiles.size() < 5) {
            recentFiles.push_back(line);
        }
    }
}

void MainWindow::saveRecentFiles() const {
    std::wstring joined;
    for (const auto& p : recentFiles) {
        joined += p + L"\r\n";
    }
    fileManager.writeTextFile(appDir + L"\\recent_files.cfg",
                              StringUtils::wideToUtf8(joined), false);
}

void MainWindow::addRecentFile(const std::wstring& path) {
    for (size_t i = 0; i < recentFiles.size(); ++i) {
        if (recentFiles[i] == path) {
            recentFiles.erase(recentFiles.begin() + static_cast<ptrdiff_t>(i));
            break;
        }
    }
    recentFiles.insert(recentFiles.begin(), path);
    if (recentFiles.size() > 5) {
        recentFiles.resize(5);
    }
    rebuildRecentMenu();
}

void MainWindow::rebuildRecentMenu() {
    while (GetMenuItemCount(hRecentMenu) > 0) {
        DeleteMenu(hRecentMenu, 0, MF_BYPOSITION);
    }
    if (recentFiles.empty()) {
        AppendMenuW(hRecentMenu, MF_STRING | MF_GRAYED, 0, L"(Empty)");
        return;
    }
    for (size_t i = 0; i < recentFiles.size(); ++i) {
        AppendMenuW(hRecentMenu, MF_STRING,
                    static_cast<UINT_PTR>(IDM_RECENT_BASE + i),
                    recentFiles[i].c_str());
    }
}

bool MainWindow::pickOpenPath(std::wstring& outPath, const wchar_t* title) {
    wchar_t fileBuf[MAX_PATH] = {};
    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hwnd;
    ofn.lpstrFilter = L"Text Files (*.txt)\0*.txt\0All Files (*.*)\0*.*\0";
    ofn.lpstrFile = fileBuf;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrTitle = title;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_HIDEREADONLY;

    if (GetOpenFileNameW(&ofn)) {
        outPath = fileBuf;
        return true;
    }
    return false;
}

bool MainWindow::pickSavePath(std::wstring& outPath,
                              const wchar_t* title,
                              const std::wstring& defaultName) {
    wchar_t fileBuf[MAX_PATH] = {};
    if (!defaultName.empty()) {
        lstrcpynW(fileBuf, defaultName.c_str(), MAX_PATH);
    }
    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hwnd;
    ofn.lpstrFilter = L"Text Files (*.txt)\0*.txt\0All Files (*.*)\0*.*\0";
    ofn.lpstrFile = fileBuf;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrDefExt = L"txt";
    ofn.lpstrTitle = title;
    ofn.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST;

    if (GetSaveFileNameW(&ofn)) {
        outPath = fileBuf;
        return true;
    }
    return false;
}
```

#### Line-by-Line Explanation of `src/MainWindow.cpp`

- **Pure C++ Helper Dialogs (`showInputDialog`, `findDlgProc`)**: Instead of needing external `.rc` resource scripts, we build crisp popup Win32 windows with `CreateWindowExW` and disable the owner window (`EnableWindow(owner, FALSE)`) while open to simulate a clean modal dialog.
- **`createControls` & `EM_SETLIMITTEXT`**: By default, a Windows `EDIT` control caps typing at ~32,000 characters unless you send `EM_SETLIMITTEXT, 0, 0`! Adding this line ensures large text files load smoothly.
- **`staticWndProc` & `WM_NCCREATE`**: Extracts `this` from `CREATESTRUCTW::lpCreateParams` and attaches it to the window handle via `SetWindowLongPtrW(hWnd, GWLP_USERDATA, ...)`, routing every Windows event into `this->handleMessage(...)`.
- **`WM_COMMAND` -> `EN_CHANGE`**: Whenever the user types, pastes, cuts, or deletes text, Windows sends `EN_CHANGE`. We ignore it during `isProgrammaticEdit` (when loading a file), otherwise we sync `DocumentState` and update `*` + word/line/char counts immediately.
- **`actionSaveFile` & File Locking**: Notice how if `fileLockEnabled` is active, we temporarily release our own OS lock before `CreateFileW(GENERIC_WRITE)` and re-acquire it immediately after — because Windows enforces our own `FILE_SHARE_READ` lock even against ourselves!
- **`WM_CLOSE`**: Enforces the exact PDF unsaved-changes check (`confirmDiscardIfDirty()`), stops the background thread cleanly (`autoSave.stop()`), releases any active lock, saves `recent_files.cfg`, and calls `DestroyWindow`.

---

### 6.8 `src/main.cpp`, `tests/test_os_engine.cpp`, & `build.bat`

#### Code: `src/main.cpp` (GUI Entry Point)

```cpp
#include "AutoSaveWorker.h"
#include "DocumentState.h"
#include "MainWindow.h"
#include "OSFileManager.h"
#include "OSLogger.h"
#include "StringUtils.h"
#include <commctrl.h>

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    INITCOMMONCONTROLSEX icc{};
    icc.dwSize = sizeof(icc);
    icc.dwICC = ICC_BAR_CLASSES;
    InitCommonControlsEx(&icc);

    std::wstring appDir = StringUtils::getExecutableDirectory();

    OSLogger logger;
    logger.initialize(appDir + L"\\notepad_os.log");
    logger.log(L"INFO", L"WinMain", L"Application starting...");

    OSFileManager fileManager(logger);
    DocumentState docState;
    AutoSaveWorker autoSave(docState, fileManager, logger, appDir);

    MainWindow mainWindow(hInstance, docState, fileManager, logger, autoSave, appDir);
    if (!mainWindow.create(nCmdShow)) {
        MessageBoxW(nullptr, L"Failed to create main window.", L"Startup Error", MB_OK | MB_ICONERROR);
        return 1;
    }

    autoSave.start(mainWindow.getHwnd(), WM_APP_AUTOSAVE_DONE);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (!TranslateAcceleratorW(mainWindow.getHwnd(), mainWindow.getAccelTable(), &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    autoSave.stop();
    logger.log(L"INFO", L"WinMain", L"Application exited cleanly.");
    logger.close();
    return static_cast<int>(msg.wParam);
}
```

#### Line-by-Line Explanation of `src/main.cpp`

- `InitCommonControlsEx(&icc)` with `ICC_BAR_CLASSES` — Registers the Windows Status Bar control class (`STATUSCLASSNAMEW`) before `CreateWindowExW` creates it.
- Creates the 4 objects in dependency order (`OSLogger` -> `OSFileManager` -> `DocumentState` -> `AutoSaveWorker` -> `MainWindow`), then starts `autoSave.start(...)`.
- The **Message Loop** (`GetMessageW` -> `TranslateAcceleratorW` -> `TranslateMessage` -> `DispatchMessageW`) keeps the app alive until `PostQuitMessage(0)` runs on exit. Notice `TranslateAcceleratorW` intercepts keyboard shortcuts like `Ctrl+S` and `Ctrl+O` before sending them as `WM_COMMAND`.

#### Code: `tests/test_os_engine.cpp` (Phases 1–4 Console Test Harness)

Use this **before** building the GUI so you can learn and verify every Windows OS call directly in the terminal!

```cpp
#include "AutoSaveWorker.h"
#include "DocumentState.h"
#include "OSFileManager.h"
#include "OSLogger.h"
#include "StringUtils.h"
#include <iostream>
#include <string>

static void printResult(const OperationResult& res) {
    std::wcout << L"[" << (res.success ? L"OK" : L"FAIL") << L"] "
               << res.apiName << L" -> " << res.message
               << L" (err=" << res.osErrorCode
               << L", bytes=" << res.bytesTransferred << L")\n";
}

int main() {
    std::wstring dir = StringUtils::getExecutableDirectory();
    OSLogger logger;
    logger.initialize(dir + L"\\test_os.log");

    OSFileManager fm(logger);
    DocumentState doc;
    AutoSaveWorker worker(doc, fm, logger, dir);
    worker.setIntervalSeconds(5);

    std::wcout << L"=== OS File Engine Console Tester (Phases 1-4) ===\n";
    std::wcout << L"Main Thread ID: " << GetCurrentThreadId() << L"\n";

    std::wstring sample = dir + L"\\sample_test.txt";
    std::wstring renamed = dir + L"\\sample_renamed.txt";
    std::wstring copied = dir + L"\\sample_copy.txt";

    // 1. Write file (with automatic .txt check)
    std::wstring fixedPath = StringUtils::ensureTxtExtension(dir + L"\\sample_test");
    printResult(fm.writeTextFile(fixedPath, "Hello from Sana'a University OS Project!\nLine 2.", false));

    // 2. Read file
    std::string content;
    bool isRO = false;
    printResult(fm.readTextFile(sample, content, isRO));
    std::wcout << L"Read content:\n" << StringUtils::utf8ToWide(content) << L"\n";

    // 3. Get File Info
    FileMetadata meta = fm.getFileInfo(sample);
    std::wcout << L"File Info -> Name: " << meta.fileName
               << L", Size: " << meta.sizeBytes
               << L", Ext: " << meta.extension
               << L", Modified: " << meta.lastModified
               << L", ReadOnly: " << (meta.isReadOnly ? L"YES" : L"NO") << L"\n";

    // 4. Test Read-Only Permission Block
    printResult(fm.setReadOnly(sample, true));
    printResult(fm.writeTextFile(sample, "Should fail because ReadOnly!", false));
    printResult(fm.setReadOnly(sample, false));

    // 5. Test Rename + Duplicate Protection
    std::wstring outPath;
    printResult(fm.copyFile(sample, copied, true));
    printResult(fm.renameFile(sample, L"sample_copy.txt", outPath)); // Must FAIL (duplicate)
    printResult(fm.renameFile(sample, L"sample_renamed.txt", outPath)); // Must SUCCEED

    // 6. Test Background Auto-Save Thread
    doc.setLoadedDocument(renamed, content, false);
    doc.updateContentFromUI("Modified in RAM -> waiting 6s for AutoSave thread...");
    worker.start(nullptr, 0);
    std::wcout << L"Waiting 6 seconds for background Auto-Save...\n";
    Sleep(6000);
    worker.stop();

    // 7. Clean up test files
    printResult(fm.deleteFile(renamed));
    printResult(fm.deleteFile(renamed + L".autosave"));
    printResult(fm.deleteFile(copied));

    std::wcout << L"Done! Open build\\test_os.log to inspect all Thread IDs & OS calls.\n";
    logger.close();
    return 0;
}
```

#### Line-by-Line Explanation of `tests/test_os_engine.cpp`

- Tests **every single core OS behavior** without needing a GUI: `.txt` extension check, `WriteFile`, `ReadFile`, `GetFileInfo`, `Read-Only` protection (`ERROR_ACCESS_DENIED`), `CopyFileW`, `Rename` duplicate rejection, background `AutoSaveWorker` thread (`Sleep(6000)` -> `.autosave` written on another Thread ID!), and `DeleteFileW`.
- Compile and run it during Phases 1–4 with:
  ```powershell
  g++ -std=c++17 -Wall -Wextra -Iinclude tests\test_os_engine.cpp src\StringUtils.cpp src\OSLogger.cpp src\OSFileManager.cpp src\DocumentState.cpp src\AutoSaveWorker.cpp -o build\test_os_engine.exe
  .\build\test_os_engine.exe
  ```

#### Code: `build.bat` (One-Click Build Script)

```bat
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
```

#### Line-by-Line Explanation of `build.bat`

- `@echo off` — Keeps terminal output clean without echoing every batch line.
- `if not exist build mkdir build` — Creates the `build` folder automatically if missing.
- `-std=c++17` — Enables C++17 features (`std::filesystem` optional, structured initializers, modern `<thread>`/`<mutex>`).
- `-Wall -Wextra` — Turns on strict compiler warnings to catch subtle bugs early.
- `-Iinclude` — Tells `g++` where to find `#include "Types.h"`, `"OSLogger.h"`, etc.
- `-lgdi32 -lcomdlg32 -lcomctl32 -luser32` — Links the Windows libraries for Fonts/Brushes (`gdi32`), File/Font Dialogs (`comdlg32`), Status Bar (`comctl32`), and Windows/Menus/Clipboard (`user32`).
- `-mwindows` — Builds a GUI desktop application (no black console window popping up behind Notepad!).

---

## 7. Step-by-Step Implementation Plan (Phases 0 to 7)

Follow these phases **in strict order**. Do not skip ahead until the current phase passes its verification check!

---

### Phase 0: Workspace & Build Verification (Day 1)
**Goal:** Confirm you can compile and run C++ + Windows API programs cleanly on your machine.
1. Create directories inside `C:\Users\User\Desktop\notepad`: `include`, `src`, `tests`, `build`, `docs`.
2. Verify `g++` works in PowerShell:
   ```powershell
   g++ --version
   ```
3. Write a 10-line sanity test in `tests\hello_win32.cpp` that calls `GetCurrentProcessId()` and `MessageBoxW(...)` and compile it with:
   ```powershell
   g++ -std=c++17 tests\hello_win32.cpp -o build\hello_win32.exe -luser32
   ```
4. **Checkpoint:** Running `.\build\hello_win32.exe` opens a Windows popup showing your Process ID.

---

### Phase 1: Foundation — `Types.h`, `StringUtils`, & `OSLogger` (Day 1–2)
**Goal:** Build encoding conversion, Windows error-to-text formatting, and thread-safe OS logging.
1. Create `include/Types.h` with `OperationResult`, `FileMetadata`, `TextStats`, and `LogEntry`.
2. Create `include/StringUtils.h` and `src/StringUtils.cpp`:
   - Implement `utf8ToWide` & `wideToUtf8`.
   - Implement `ensureTxtExtension` (e.g., `"mydoc"` -> `"mydoc.txt"`, `"report.log"` -> `"report.log"`).
   - Implement `formatWindowsError(DWORD err)` using `FormatMessageW`.
3. Create `include/OSLogger.h` and `src/OSLogger.cpp`:
   - Open `build/notepad_os.log` using `CreateFileW` + `SetFilePointerEx(..., FILE_END)`.
   - Protect writes with `std::mutex`.
   - Format timestamps using `GetLocalTime(&st)` and thread IDs using `GetCurrentThreadId()`.
4. **Checkpoint:** Write a quick test in `tests\test_os_engine.cpp` that logs 3 test lines (including an Arabic path and a simulated `formatWindowsError(5)` -> `"Access is denied."`) and open `notepad_os.log` to verify UTF-8 text is clean and readable.

---

### Phase 2: Core OS File Engine — `OSFileManager` + Console Verification (Day 2–4)
**Goal:** Implement and master **all 10 OS file/metadata/permission functions** BEFORE touching any GUI!
1. Implement `readTextFile`:
   - Check attributes (`GetFileAttributesW`), store `isReadOnly`.
   - Open with `CreateFileW(..., GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr)`.
   - Read size via `GetFileSizeEx`, allocate `std::string`, loop `ReadFile` until all bytes are read, call `CloseHandle`.
   - Return clear `OperationResult` on error (`INVALID_HANDLE_VALUE`).
2. Implement `writeTextFile`:
   - Check `GetFileAttributesW`: if `FILE_ATTRIBUTE_READONLY`, fail cleanly with `ERROR_ACCESS_DENIED` and descriptive message!
   - If backup flag is on and file exists, call `CopyFileW(path, path + L".bak", FALSE)`.
   - Open with `CreateFileW(..., GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr)`.
   - Write all bytes via `WriteFile`, call `FlushFileBuffers`, then `CloseHandle`.
3. Implement `deleteFile`:
   - Call `DeleteFileW(path)`.
   - Handle missing file, Read-Only file (`ERROR_ACCESS_DENIED`), or locked file (`ERROR_SHARING_VIOLATION`).
4. Implement `renameFile`:
   - Build destination path in same folder (`getDirectoryPart(oldPath) + L"\\" + newName`).
   - Check duplicate: `if (GetFileAttributesW(newPath.c_str()) != INVALID_FILE_ATTRIBUTES)` -> return error `"A file with that name already exists!"`.
   - Call `MoveFileExW(oldPath.c_str(), newPath.c_str(), 0)`.
5. Implement `copyFile` and `moveFile`:
   - `copyFile`: call `CopyFileW(src, dst, !allowOverwrite)`.
   - `moveFile`: call `MoveFileExW(src, dst, allowOverwrite ? (MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING) : MOVEFILE_COPY_ALLOWED)`.
6. Implement `getFileInfo` & `setReadOnly`:
   - Retrieve `FullPath`, `Size`, `Extension`, `LastModified` (via `GetFileTime` -> `FileTimeToSystemTime` -> `SystemTimeToTzSpecificLocalTime`), `isReadOnly`.
   - Implement `setReadOnly(path, bool)` via `SetFileAttributesW`.
7. Implement `acquireLock` / `releaseLock` (Bonus File Locking):
   - Open `CreateFileW` + `LockFileEx(h, LOCKFILE_EXCLUSIVE_LOCK | LOCKFILE_FAIL_IMMEDIATELY, ...)` or shared read lock (`FILE_SHARE_READ`) and cleanly unlock/close.
8. **Checkpoint:** Expand `tests\test_os_engine.cpp` into an interactive console menu (`1.Write, 2.Read, 3.Info, 4.Toggle ReadOnly, 5.Delete, 6.Rename, 7.Copy, 8.Move`) and verify every success & failure scenario in PowerShell!

---

### Phase 3: Document Model & Text Utilities — `DocumentState` (Day 5)
**Goal:** Manage document state, statistics, search/replace, and undo/redo safely.
1. Implement `DocumentState` with `std::mutex docMutex`.
2. Add state methods: `resetToNew()`, `setLoadedDocument()`, `updateContentFromUI()`, `markSaved()`, `isDirty()`, `isReadOnly()`, `getCurrentPath()`.
3. Add `computeStats()`: count lines (`\n` + 1), words (whitespace transitions), and characters (Unicode code points or `wchar_t` excluding `\r`).
4. Add `findNext()` and `replaceAll()` (case-sensitive and case-insensitive options).
5. **Checkpoint:** Add unit tests in `tests\test_os_engine.cpp` verifying word/line counts, Find & Replace, and `isDirty` state transitions.

---

### Phase 4: Background Auto-Save Thread — `AutoSaveWorker` (Day 6)
**Goal:** Add safe OS-level multithreading (`std::thread`) and synchronization (`std::mutex` + `std::condition_variable`).
1. Implement `AutoSaveWorker::start()`, `stop()`, and `runLoop()`.
2. Use `cv.wait_for(lock, std::chrono::seconds(intervalSeconds), ...)` instead of `Sleep(15000)`!
   - **Why?** If the user clicks Exit while Auto-Save is sleeping, `Sleep(15000)` would freeze the app for up to 15 seconds on exit! `condition_variable::wait_for` wakes up **instantly** (0 ms delay) when `stop()` calls `cv.notify_all()`!
3. When waking up after interval:
   - Call `docState.getSnapshotForAutoSave(...)` (fast mutex lock).
   - Write `.autosave` recovery file using `OSFileManager::writeTextFile(...)`.
   - Log exact thread ID (`GetCurrentThreadId()`) to `OSLogger`.
4. **Checkpoint:** Run a console test where text is modified, wait 5 seconds, verify `.autosave` appears on disk and `notepad_os.log` shows a **different Thread ID** (`TID`) than the main thread, and verify exit takes < 10ms!

---

### Phase 5: Native Windows GUI — `MainWindow` & `main.cpp` (Day 7–10)
**Goal:** Build the clean, responsive Win32 Notepad desktop application.
1. **Step 5.1 (Window Skeleton + Menu + EDIT Control):**
   - Register window class (`RegisterClassExW`), create main window (`CreateWindowExW`), create multi-line `EDIT` child (`WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_AUTOHSCROLL | ES_NOHIDESEL`), create Status Bar (`STATUSCLASSNAMEW`), and attach Menu Bar.
   - Note: `ES_NOHIDESEL` keeps text selection visible even when opening Find/Replace!
   - Handle `WM_SIZE` to resize `EDIT`, Log Panel, and Status Bar automatically when window is resized.
2. **Step 5.2 (Text Editing & Unsaved Changes Guard):**
   - Intercept `EN_CHANGE` notification inside `WM_COMMAND` -> update `DocumentState` & Status Bar stats + window title (`*filename - Mini Notepad`).
   - Connect Edit menu actions (`Undo`, `Cut`, `Copy`, `Paste`, `Delete`, `Select All`) to `SendMessageW(hEdit, WM_CUT / WM_COPY / WM_PASTE / WM_CLEAR / EM_UNDO / EM_SETSEL, ...)`.
   - Implement `confirmDiscardIfDirty()` showing exact prompt:
     *"توجد تعديلات لم يتم حفظها. هل تريد حفظ الملف قبل الإغلاق؟"* (plus English clarity) with Yes / No / Cancel.
   - Intercept `WM_CLOSE` -> run `confirmDiscardIfDirty()`, stop `AutoSaveWorker`, release lock handle, save config, `DestroyWindow`.
3. **Step 5.3 (File Open, Save, Save As Dialogs):**
   - Wire `GetOpenFileNameW` and `GetSaveFileNameW` (`commdlg.h`).
   - Enforce `.txt` extension via `ensureTxtExtension()`.
   - When Read-Only file is opened, display `[Read-Only]` in Status Bar and warn if user tries to overwrite via Save (offering Save As).
4. **Step 5.4 (File Management Dialogs — Delete, Rename, Copy, Move, File Info):**
   - **Delete:** Pick file -> `MessageBoxW` confirmation -> `OSFileManager::deleteFile` -> show error if permission denied.
   - **Rename:** Pick file -> lightweight input modal dialog for new filename -> `OSFileManager::renameFile` (with duplicate check).
   - **Copy & Move:** Pick source file (`GetOpenFileNameW`) -> pick destination (`GetSaveFileNameW`) -> overwrite check if needed -> `copyFile` / `moveFile`.
   - **File Info Dialog:** Show `FileMetadata` cleanly (Name, Full Path, Size, Type/Extension, Last Modified, Writable vs Read-Only) + a button to Toggle Read-Only!
5. **Step 5.5 (Live OS Log Panel + Startup Recovery Check):**
   - Add a read-only bottom log viewer (`EDIT` or `LISTBOX`) updated via custom `WM_APP_NEW_LOG` messages (`PostMessageW`) so background threads never touch GUI controls directly (critical Win32 rule: only the UI thread updates GUI windows!).
   - On startup, check if `autosave_untitled.tmp` exists from a crash and offer recovery.

---

### Phase 6: Bonus Excellence Features & Polish (Day 11–12)
**Goal:** Add high-impact, low-risk features that earn maximum bonus points.
1. **Find & Replace Dialog (`FindReplaceDlg`):** Uses standard Windows `FindTextW` / `ReplaceTextW` (`commdlg.h`) OR a clean custom Win32 modal dialog.
2. **Font Picker (`ChooseFontW`):** Let user change font family, size, style, and text color (`WM_CTLCOLOREDIT`).
3. **Dark Mode Toggle:** Use `WM_CTLCOLOREDIT` + `CreateSolidBrush(RGB(30, 30, 30))` + `SetTextColor(hdc, RGB(230, 230, 230))`.
4. **Recent Files List:** Save/load up to 5 recent file paths in `recent_files.cfg` and populate `File -> Recent Files` dynamically.
5. **Keyboard Shortcuts (`CreateAcceleratorTableW`):** `Ctrl+N`, `Ctrl+O`, `Ctrl+S`, `Ctrl+Shift+S`, `Ctrl+F`, `Ctrl+H`, `Ctrl+A`.
6. **Build Script (`build.bat`):**
   ```bat
   @echo off
   if not exist build mkdir build
   g++ -std=c++17 -Wall -Wextra -Iinclude src\*.cpp -o build\MiniNotepad.exe -lgdi32 -lcomdlg32 -lcomctl32 -luser32 -mwindows
   if %errorlevel% neq 0 (
       echo BUILD FAILED!
       exit /b 1
   )
   echo BUILD SUCCEEDED: build\MiniNotepad.exe
   ```

---

### Phase 7: Final Verification, Report Writing, & Packaging (Day 13–14)
1. Run every test case in Section 8 and capture screenshots of:
   - Normal editing + stats + status bar
   - Opening a Read-Only file & attempting Save (showing OS `ERROR_ACCESS_DENIED` handling)
   - File Properties dialog showing all metadata fields
   - Live OS Log / `notepad_os.log` showing different Thread IDs for Main vs Auto-Save
   - Copy, Move, Rename duplicate-file check, and Delete confirmation + permission error
2. Write the 8–12 page Academic Report in Word/Docs and export as PDF.
3. Build a concise 8–10 slide Presentation (`.pptx`) with your flowcharts and live demo screenshots.
4. Package into the exact `.zip` filename required.

---

## 8. Testing Matrix & Edge-Case Verification

Test **every single row** before submitting:

| Test ID | Scenario | Steps | Expected Result |
|---|---|---|---|
| **T01** | New File (Clean) | Click File -> New when text is empty | Clears cleanly with no warning |
| **T02** | New File (Dirty) | Type text, click File -> New | Warning appears; Cancel keeps text, No discards, Yes runs Save |
| **T03** | Open Valid File | Open `.txt` file containing English + Arabic text | Text renders properly; title shows filename; log shows `CreateFileW` + `ReadFile` + bytes |
| **T04** | Open Missing File | Try opening deleted/non-existent path | Error message displays OS error (`File not found`); app stays stable |
| **T05** | Edit & Clipboard | Select text -> Cut -> Paste -> Copy -> Paste -> Undo | All operations work via Windows Clipboard; stats & `*` dirty indicator update |
| **T06** | Save As `.txt` Check | Save new document typing `myfile` without `.txt` | Saves automatically as `myfile.txt`; `.bak` not created for brand new file |
| **T07** | Read-Only Permission | Mark file Read-Only (via OS or app toggle), open it, edit, press Save | Save blocks overwrite, explains Read-Only (`ERROR_ACCESS_DENIED`), offers Save As |
| **T08** | Close Unsaved Guard | Type text, click Window `[X]` or File -> Exit | Displays `"توجد تعديلات لم يتم حفظها. هل تريد حفظ الملف قبل الإغلاق؟"` with Yes/No/Cancel |
| **T09** | Delete Confirmation | Select Delete File -> choose test file | Confirmation prompt appears BEFORE `DeleteFileW`; Cancel aborts; Yes deletes |
| **T10** | Delete Permission/Lock Error | Try deleting a Read-Only file or file locked by another process | App catches `DeleteFileW == FALSE`, prints `GetLastError()` message, does not crash |
| **T11** | Rename Duplicate Check | Rename `a.txt` to `b.txt` when `b.txt` already exists | App detects duplicate via `GetFileAttributesW`, blocks overwrite, shows warning |
| **T12** | Copy & Move File | Copy `a.txt` to folder B; Move `a.txt` to folder C | Both files verify on disk; log records `CopyFileW` and `MoveFileExW` |
| **T13** | File Information | Open File Info on an existing file | Displays Name, Full Path, Size, Extension, Last Modified Date, Writable/Read-Only |
| **T14** | File Locking | Open `test.txt` with File Lock enabled; try editing/deleting it from Notepad/Explorer | Windows blocks external modification while locked; releasing lock restores access |
| **T15** | Auto-Save Thread | Type text, wait 15 seconds without pressing Ctrl+S | `.autosave` file appears on disk; log shows background `TID`; closing app exits immediately |

---

## 9. Report, Presentation, Oral Defense, & Submission Checklist

### 9.1 Required Academic Report Structure (8–12 Pages, PDF)

Per **Section 6** of the project PDF, your report (excluding cover page and appendices) should be **8 to 12 pages** and include these **exact 13 sections**:

1. **صفحة الغلاف (Cover Page):** University logo, Faculty/Department, Course Name (`نظم التشغيل`), Instructor (`أ.د. شرف الحمدي`), Project Title, Student Name(s) & ID(s), Semester (2nd Semester 2026).
2. **عنوان المشروع (Project Title):** *تصميم وتنفيذ محرر نصوص مصغّر (Mini Notepad / Text Editor) باستخدام C++ وخدمات نظام التشغيل Windows*.
3. **أسماء الطلبة وأرقامهم الجامعية (Student Names & University IDs).**
4. **مقدمة عن المشروع (Introduction):** What a text editor is and how it bridges user space and OS file/process services.
5. **أهمية المشروع (Importance):** Connecting OS theory (file systems, system calls, permissions, concurrency) to practical software.
6. **أهداف المشروع (Objectives):** Bullet list covering file CRUD, read/write I/O, permission handling, error reporting, and threaded auto-save.
7. **المتطلبات الوظيفية (Functional Requirements):** List all 10 core features + Auto-Save + bonus features implemented.
8. **لغة البرمجة والأدوات المستخدمة (Programming Language & Tools):** C++17, MSYS2 MinGW-w64 `g++ 16.2.0`, Win32 API (`windows.h`, `commdlg.h`, `commctrl.h`), VS Code, Mermaid diagrams.
9. **تصميم البرنامج (Program Design):** Include your **4-Layer Architecture Diagram**, **Master Lifecycle Flowchart**, **Operation Flowcharts**, and **Document State Diagram** from Section 4!
10. **شرح الوظائف التي تم تنفيذها (Explanation of Implemented Functions):** Explain each module + attach clean screenshots of your running GUI.
11. **خدمات نظام التشغيل أو الدوال المستخدمة (OS Services & APIs Used):** **CRITICAL SECTION!** Include a detailed table explaining `CreateFileW`, `ReadFile`, `WriteFile`, `CloseHandle`, `DeleteFileW`, `MoveFileExW`, `CopyFileW`, `GetFileAttributesW`, `SetFileAttributesW`, `GetFileSizeEx`, `GetFileTime`, `LockFileEx`, `GetLastError`, `FormatMessageW`, `std::thread`, and `std::mutex`.
12. **النتائج والتوصيات (Results & Recommendations):** Summarize test verification results + future enhancements (e.g., UTF-16 BOM files, multi-tab UI, syntax highlighting).
13. **المراجع والمصادر المستخدمة (References):** Operating System Concepts (Silberschatz), Microsoft Learn Win32 File Management & Synchronization Docs, C++ Reference (`std::thread`, `std::mutex`).

---

### 9.2 Team Role Split (If Working as 2 Students)

Per **Section 8**, max team size is 2 students, and **both students must understand and explain all code**:
- **Student A (OS Engine & Concurrency Lead):** `Types.h`, `StringUtils`, `OSLogger`, `OSFileManager` (all Win32 APIs, permissions, locking), `AutoSaveWorker` (threads & mutexes), Console Test Suite.
- **Student B (Document Logic, GUI & Documentation Lead):** `DocumentState`, `MainWindow` (menus, `EDIT` control, Clipboard, dialogs, Find/Replace, Dark Mode, Live Log Drawer), Screenshots, Report PDF & Presentation.
- **Joint Review Rule:** Before defense day, Student A walks Student B through `OSFileManager` + `AutoSaveWorker`, and Student B walks Student A through `MainWindow` + `DocumentState`.

---

### 9.3 Top 8 Oral Defense Questions & Model Answers

Be ready to answer these clearly during your project discussion:

1. **Q: Why did you use `CreateFileW` / `ReadFile` / `WriteFile` instead of `std::ifstream` / `std::ofstream`?**  
   **A:** `CreateFileW` and `ReadFile`/`WriteFile` are direct Win32 OS System APIs. They expose kernel `HANDLE`s, sharing/locking modes (`dwShareMode`), file creation flags, exact byte transfer counts, and detailed kernel error codes (`GetLastError()`), directly demonstrating how user programs interact with the OS kernel.
2. **Q: Why do you always call `CloseHandle(hFile)` after reading or writing?**  
   **A:** Every open `HANDLE` consumes a kernel handle table entry and may hold a file lock. Not closing it causes a resource leak and prevents subsequent Delete or Rename calls from succeeding (`ERROR_SHARING_VIOLATION`).
3. **Q: How does your program detect and handle a Read-Only file?**  
   **A:** It calls `GetFileAttributesW()` and checks `(attrs & FILE_ATTRIBUTE_READONLY)`. When Read-Only, it displays a `[Read-Only]` status badge and refuses direct overwrite on Save (or handles `ERROR_ACCESS_DENIED = 5`), offering *Save As* instead.
4. **Q: What happens when renaming a file to an already existing filename?**  
   **A:** Before calling `MoveFileExW`, our code calls `GetFileAttributesW(newPath)` to verify the target does not exist, and calls `MoveFileExW` without `MOVEFILE_REPLACE_EXISTING`, preventing accidental data loss.
5. **Q: How does Auto-Save avoid crashing or corrupting data while the user is typing?**  
   **A:** `DocumentState` protects `contentUtf8` and `isDirty` with a `std::mutex`. The Auto-Save thread acquires a `std::lock_guard`, copies a quick snapshot into local variables, releases the mutex immediately, and performs slow disk I/O outside the lock so the UI never freezes and no race condition occurs.
6. **Q: Why did you use `std::condition_variable::wait_for` instead of `Sleep(15000)` in the Auto-Save thread?**  
   **A:** `Sleep(15000)` cannot wake up early when the user closes the program, causing up to a 15-second hang on exit. With `condition_variable`, calling `cv.notify_all()` on shutdown wakes the thread immediately so `join()` finishes in milliseconds.
7. **Q: How does your program prevent another app from modifying the file while open?**  
   **A:** Using `CreateFileW` with `dwShareMode = FILE_SHARE_READ` (allowing others to read but blocking writes/deletes) and `LockFileEx`, any external write attempt receives a sharing/lock violation from Windows.
8. **Q: Why did you convert strings between `std::string` (UTF-8) and `std::wstring` (UTF-16)?**  
   **A:** Windows NT/10/11 kernel APIs (`W` functions) expect UTF-16 `wchar_t` strings, whereas standard `.txt` files typically store UTF-8 bytes. Converting with `MultiByteToWideChar` and `WideCharToMultiByte` ensures Arabic and English text and filenames work properly.

---

### 9.4 Final Submission Packaging Checklist

Per **Section 7** of the PDF:
- [ ] `MiniNotepad.exe` compiled and tested standalone (verify running it from outside MSYS2 terminal works!).
  - *Tip:* If MSYS2 UCRT64 runtime DLLs (like `libstdc++-6.dll` or `libwinpthread-1.dll`) are required on another PC without MSYS2 installed, compile your final release `.exe` with `-static`:
    ```powershell
    g++ -std=c++17 -O2 -static -Iinclude src\*.cpp -o build\MiniNotepad.exe -lgdi32 -lcomdlg32 -lcomctl32 -luser32 -mwindows
    ```
- [ ] Academic Report exported as `.pdf` (8–12 pages excluding cover & appendices, all 13 sections included).
- [ ] Short Presentation saved (`.pptx` / `.pdf`).
- [ ] Everything compressed into ONE `.zip` file named **exactly** as specified:
  - **Individual:** `OS_Notepad_StudentName_StudentID.zip`
  - **Team (2 students):** `OS_Notepad_TeamNumber.zip`

---

> **Next Step When You Are Ready:**  
> Tell me whenever you want to start **Phase 0 & Phase 1**, and we will build and test each file step-by-step together while explaining every line!
