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

### 6.2 `include/StringUtils.h` — Encoding & Path Helpers

Why this exists: Every Win32 `W` API uses `std::wstring` (UTF-16), while `.txt` files on disk are normally saved in UTF-8 (`std::string`).
- `std::wstring utf8ToWide(const std::string& utf8)` — calls `MultiByteToWideChar(CP_UTF8, ...)`
- `std::string wideToUtf8(const std::wstring& wide)` — calls `WideCharToMultiByte(CP_UTF8, ...)`
- `std::wstring ensureTxtExtension(const std::wstring& path)` — extracts filename; if there is no `.ext`, appends `.txt` (satisfies Requirement #5: *"التأكد من امتداد الملف، مثل .txt"*).
- `std::wstring getDirectoryPart(const std::wstring& fullPath)`
- `std::wstring getFileNamePart(const std::wstring& fullPath)`
- `std::wstring getExtensionPart(const std::wstring& fullPath)`
- `std::wstring formatWindowsError(DWORD errorCode)` — calls `FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM, ...)` to convert numeric error codes into clear descriptions.

---

### 6.3 `include/OSLogger.h` — Thread-Safe Logger & Live UI Observer

- **Pattern:** Singleton or shared reference passed to `OSFileManager` and `AutoSaveWorker`.
- **Internal Mutex:** `std::mutex logMutex` so main UI thread and background Auto-Save thread never scramble log lines.
- **Methods:**
  - `bool initialize(const std::wstring& logFilePath)` — opens `notepad_os.log` using `CreateFileW(..., GENERIC_WRITE, FILE_SHARE_READ, nullptr, OPEN_ALWAYS, ...)` and seeks to end (`SetFilePointerEx` with `FILE_END`).
  - `void log(const std::wstring& level, const std::wstring& apiCall, const std::wstring& details)` — formats `[YYYY-MM-DD HH:MM:SS] [TID:1234] [INFO] CreateFileW -> ...`, writes to `notepad_os.log` via `WriteFile`, and triggers optional UI callback (`PostMessageW`) so the Live OS Log Drawer updates immediately!
  - `void close()` — calls `CloseHandle`.

---

### 6.4 `include/OSFileManager.h` — Core Windows OS Interface

Every function returns `OperationResult` (or fills `FileMetadata`) and logs its exact Win32 API calls to `OSLogger`.

| Method | Exact Win32 OS APIs Called | Purpose & Edge Cases Handled |
|---|---|---|
| `readTextFile(path, outUtf8)` | `GetFileAttributesW`, `CreateFileW(GENERIC_READ)`, `GetFileSizeEx`, `ReadFile`, `CloseHandle` | Checks existence; detects Read-Only; handles files >0 bytes cleanly in chunks; reports `ERROR_FILE_NOT_FOUND`, `ERROR_ACCESS_DENIED`, `ERROR_SHARING_VIOLATION` |
| `writeTextFile(path, utf8, createBackup)` | `GetFileAttributesW`, `CopyFileW` (`.bak`), `CreateFileW(GENERIC_WRITE)`, `WriteFile`, `FlushFileBuffers`, `CloseHandle` | Blocks/warns if `FILE_ATTRIBUTE_READONLY`; creates `.bak` before overwrite if enabled; ensures all bytes written; flushes kernel cache |
| `deleteFile(path)` | `GetFileAttributesW`, `DeleteFileW` | Verifies existence first; handles `ERROR_ACCESS_DENIED` (Read-Only or no permission) and `ERROR_SHARING_VIOLATION` (open in another app) |
| `renameFile(oldPath, newNameOnly, outNewPath)` | `GetFileAttributesW` (duplicate check), `MoveFileExW(oldPath, newPath, 0)` | Builds `newPath` in same folder; **explicitly checks** `GetFileAttributesW(newPath) != INVALID_FILE_ATTRIBUTES` before calling `MoveFileExW` to prevent overwriting an existing file |
| `copyFile(srcPath, dstPath, allowOverwrite)` | `GetFileAttributesW`, `CopyFileW(src, dst, !allowOverwrite)` | Copies to destination; verifies overwrite consent first |
| `moveFile(srcPath, dstPath, allowOverwrite)` | `GetFileAttributesW`, `MoveFileExW(src, dst, flags)` | Uses `MOVEFILE_COPY_ALLOWED` so moving across drives (`C:` to `D:`) also works! |
| `getFileInfo(path)` | `GetFullPathNameW`, `GetFileAttributesW`, `CreateFileW` (metadata read), `GetFileSizeEx`, `GetFileTime`, `FileTimeToSystemTime`, `SystemTimeToTzSpecificLocalTime`, `CloseHandle` | Returns complete `FileMetadata` (Name, Full Path, Size, Extension, Last Modified Date, Writable vs Read-Only) |
| `setReadOnly(path, readOnly)` | `GetFileAttributesW`, `SetFileAttributesW` | Lets student demonstrate toggling Read-Only permissions right inside the app! |
| `acquireLock(path, outHandle)` | `CreateFileW(GENERIC_READ, FILE_SHARE_READ, OPEN_EXISTING)`, `LockFileEx` | Optional file-locking feature: keeps an open read handle with restricted sharing so external apps cannot delete/overwrite the active file |
| `releaseLock(handle)` | `UnlockFileEx`, `CloseHandle` | Releases OS lock cleanly before saving, deleting, renaming, or closing |

---

### 6.5 `include/DocumentState.h` — Thread-Safe Document & Text Operations

- **Thread-Safe Members (guarded by `mutable std::mutex docMutex`):**
  - `std::wstring currentPath` (empty if Untitled)
  - `std::string contentUtf8` (latest synchronized text)
  - `bool isDirty` (`true` if unsaved modifications exist)
  - `bool isReadOnly` (`true` if opened file has `FILE_ATTRIBUTE_READONLY`)
  - `bool needsAutoSave` (`true` if edited since last auto-save snapshot)
  - `HANDLE activeLockHandle` (`INVALID_HANDLE_VALUE` if unlocked)
  - `std::vector<std::string> undoStack` / `redoStack` (optional bonus multi-step undo/redo)
- **Key Methods:**
  - `resetToNew()`
  - `setLoadedDocument(path, content, readOnly)`
  - `updateContentFromUI(newUtf8)` — updates `contentUtf8`, sets `isDirty = true`, `needsAutoSave = true`
  - `markSaved(path, readOnly)` — sets `isDirty = false`, `needsAutoSave = false`, updates `currentPath`
  - `getSnapshotForAutoSave(outPath, outContent, outShouldSave)` — **fast mutex lock** just to copy strings and return immediately!
  - `computeStats(const std::wstring& text)` — calculates characters, words, lines (`TextStats`).
  - `findNext(text, query, startPos, matchCase)` and `replaceAll(text, findQuery, replaceWith, matchCase)`.

---

### 6.6 `include/AutoSaveWorker.h` — Background Thread Manager

- **Members:**
  - `DocumentState& docState`
  - `OSFileManager& fileManager`
  - `OSLogger& logger`
  - `HWND notifyHwnd` (main window handle to notify on auto-save completion)
  - `std::thread workerThread`
  - `std::mutex cvMutex`
  - `std::condition_variable cv`
  - `std::atomic<bool> stopRequested{false}`
  - `std::atomic<bool> enabled{true}`
  - `int intervalSeconds = 15`
- **Methods:**
  - `void start(HWND hMainWnd)`
  - `void stop()` — sets `stopRequested = true`, calls `cv.notify_all()`, calls `if (workerThread.joinable()) workerThread.join();`
  - `void setEnabled(bool on)` / `void setInterval(int seconds)`
  - `void runLoop()` — private thread entry point.

---

### 6.7 `include/MainWindow.h` — Native Win32 GUI Layout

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
1. **File (`ملف`)**
   - `New` (`Ctrl+N`) — Req #1
   - `Open...` (`Ctrl+O`) — Req #2
   - `Recent Files >` (Submenu) — Bonus
   - `Save` (`Ctrl+S`) — Req #4
   - `Save As...` (`Ctrl+Shift+S`) — Req #5
   - `Exit` (`Alt+F4`) — Req #6
2. **Edit (`تحرير`)**
   - `Undo` (`Ctrl+Z`) — Bonus
   - `Cut` (`Ctrl+X`) — Req #3
   - `Copy` (`Ctrl+C`) — Req #3
   - `Paste` (`Ctrl+V`) — Req #3
   - `Delete Selection` (`Del`) — Req #3
   - `Select All` (`Ctrl+A`) — Req #3
   - `Find & Replace...` (`Ctrl+F` / `Ctrl+H`) — Bonus
3. **File Ops (`إدارة الملفات`)** *(Highlights the OS File Management features explicitly!)*
   - `Delete a File...` — Req #7
   - `Rename a File...` — Req #8
   - `Copy a File...` — Req #9
   - `Move a File...` — Req #9
   - `---`
   - `File Properties / Info...` — Req #10
   - `Toggle Read-Only Attribute...` — Permission Demo!
   - `Toggle File Lock on Open File` — OS Locking Demo!
4. **Tools (`أدوات`)**
   - `Auto-Save Enabled (15s)` (Checkmark toggle) — Req #11 (OS Thread)
   - `Create Backup (.bak) on Save` (Checkmark toggle) — Bonus
   - `Open OS Log File (notepad_os.log)` — Bonus
5. **View (`عرض`)**
   - `Font & Text Color...` — Bonus
   - `Toggle Dark Mode` — Bonus
   - `Show/Hide Live OS Log Panel` — Awesome for Project Presentation & Defense!
6. **Help (`مساعدة`)**
   - `OS Concepts Used in This Project` (Quick summary popup)
   - `About` (Student Name, ID, Sana'a University, Course & Instructor)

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
