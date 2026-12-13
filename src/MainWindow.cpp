#include "MainWindow.h"
#include "StringUtils.h"
#include <commctrl.h>
#include <commdlg.h>
#include <sstream>

namespace {

constexpr int IDC_MAIN_EDIT = 101;
constexpr int IDC_STATUSBAR = 102;
constexpr int IDC_LOG_EDIT = 103;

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

    IDM_OPS_DELETE = 1201,
    IDM_OPS_RENAME,
    IDM_OPS_COPY,
    IDM_OPS_MOVE,
    IDM_OPS_INFO,
    IDM_OPS_TOGGLE_RO,

    IDM_TOOLS_AUTOSAVE = 1301,
    IDM_TOOLS_OPEN_LOG,

    IDM_HELP_ABOUT = 1401
};

struct InputState {
    HWND hEdit = nullptr;
    bool ok = false;
    bool closed = false;
    std::wstring text;
};

LRESULT CALLBACK inputBoxProc(HWND dlg, UINT msg, WPARAM wParam, LPARAM lParam) {
    auto* st = reinterpret_cast<InputState*>(GetWindowLongPtrW(dlg, GWLP_USERDATA));
    if (msg == WM_CREATE) {
        auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
        SetWindowLongPtrW(dlg, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(cs->lpCreateParams));
        return 0;
    }
    if (msg == WM_COMMAND && st) {
        if (LOWORD(wParam) == IDOK) {
            int len = GetWindowTextLengthW(st->hEdit);
            st->text.resize(static_cast<size_t>(len + 1), L'\0');
            GetWindowTextW(st->hEdit, &st->text[0], len + 1);
            st->text.resize(static_cast<size_t>(len));
            st->ok = true;
            st->closed = true;
            DestroyWindow(dlg);
            return 0;
        }
        if (LOWORD(wParam) == IDCANCEL) {
            st->closed = true;
            DestroyWindow(dlg);
            return 0;
        }
    }
    if (msg == WM_CLOSE) {
        if (st) st->closed = true;
        DestroyWindow(dlg);
        return 0;
    }
    return DefWindowProcW(dlg, msg, wParam, lParam);
}

bool askNewNameDialog(HWND owner, HINSTANCE hInst, const std::wstring& oldName, std::wstring& outName) {
    static bool registered = false;
    const wchar_t* cls = L"SimpleRenameDlg";
    if (!registered) {
        WNDCLASSW wc{};
        wc.lpfnWndProc = inputBoxProc;
        wc.hInstance = hInst;
        wc.hCursor = LoadCursorW(nullptr, reinterpret_cast<LPCWSTR>(IDC_ARROW));
        wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);
        wc.lpszClassName = cls;
        RegisterClassW(&wc);
        registered = true;
    }

    InputState st;
    HWND dlg = CreateWindowExW(
        WS_EX_DLGMODALFRAME, cls, L"Rename File",
        WS_POPUP | WS_CAPTION | WS_SYSMENU,
        300, 250, 380, 150, owner, nullptr, hInst, &st);
    if (!dlg) return false;

    HFONT f = reinterpret_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
    HWND lbl = CreateWindowExW(0, L"STATIC", L"Enter new filename:", WS_CHILD | WS_VISIBLE,
                               15, 12, 330, 20, dlg, nullptr, hInst, nullptr);
    st.hEdit = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", oldName.c_str(),
                               WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
                               15, 36, 335, 24, dlg, nullptr, hInst, nullptr);
    HWND bOk = CreateWindowExW(0, L"BUTTON", L"OK", WS_CHILD | WS_VISIBLE | BS_DEFPUSHBUTTON,
                               185, 72, 75, 26, dlg, reinterpret_cast<HMENU>(IDOK), hInst, nullptr);
    HWND bCancel = CreateWindowExW(0, L"BUTTON", L"Cancel", WS_CHILD | WS_VISIBLE,
                                   275, 72, 75, 26, dlg, reinterpret_cast<HMENU>(IDCANCEL), hInst, nullptr);

    SendMessageW(lbl, WM_SETFONT, reinterpret_cast<WPARAM>(f), TRUE);
    SendMessageW(st.hEdit, WM_SETFONT, reinterpret_cast<WPARAM>(f), TRUE);
    SendMessageW(bOk, WM_SETFONT, reinterpret_cast<WPARAM>(f), TRUE);
    SendMessageW(bCancel, WM_SETFONT, reinterpret_cast<WPARAM>(f), TRUE);

    EnableWindow(owner, FALSE);
    ShowWindow(dlg, SW_SHOW);
    SetFocus(st.hEdit);

    MSG msg{};
    while (!st.closed && GetMessageW(&msg, nullptr, 0, 0)) {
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
    if (st.ok) outName = st.text;
    return st.ok;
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
    hFont = CreateFontW(-16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                        DEFAULT_QUALITY, FIXED_PITCH | FF_MODERN, L"Consolas");
}

MainWindow::~MainWindow() {
    if (hAccel) DestroyAcceleratorTable(hAccel);
    if (hFont) DeleteObject(hFont);
}

bool MainWindow::create(int nCmdShow) {
    const wchar_t* cls = L"MiniNotepadWindow";
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = MainWindow::staticWndProc;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIconW(nullptr, reinterpret_cast<LPCWSTR>(IDI_APPLICATION));
    wc.hCursor = LoadCursorW(nullptr, reinterpret_cast<LPCWSTR>(IDC_ARROW));
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.lpszClassName = cls;
    if (!RegisterClassExW(&wc)) return false;

    createMenuBar();
    hwnd = CreateWindowExW(
        0, cls, L"Untitled - Mini Notepad (OS Project)",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 860, 600,
        nullptr, hMenuBar, hInstance, this);
    if (!hwnd) return false;

    createControls();
    ACCEL accels[] = {
        {static_cast<BYTE>(FVIRTKEY | FCONTROL), 'N', IDM_FILE_NEW},
        {static_cast<BYTE>(FVIRTKEY | FCONTROL), 'O', IDM_FILE_OPEN},
        {static_cast<BYTE>(FVIRTKEY | FCONTROL), 'S', IDM_FILE_SAVE},
        {static_cast<BYTE>(FVIRTKEY | FCONTROL), 'A', IDM_EDIT_SELECTALL},
        {static_cast<BYTE>(FVIRTKEY | FCONTROL), 'Z', IDM_EDIT_UNDO}
    };
    hAccel = CreateAcceleratorTableW(accels, 5);
    layoutChildren();
    logger.setUiNotifyWindow(hwnd, WM_APP_NEW_LOG);
    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);
    updateTitleAndStatus();
    appendPendingLogs();
    return true;
}

void MainWindow::createMenuBar() {
    hMenuBar = CreateMenu();

    HMENU hFile = CreatePopupMenu();
    AppendMenuW(hFile, MF_STRING, IDM_FILE_NEW, L"&New\tCtrl+N");
    AppendMenuW(hFile, MF_STRING, IDM_FILE_OPEN, L"&Open...\tCtrl+O");
    AppendMenuW(hFile, MF_STRING, IDM_FILE_SAVE, L"&Save\tCtrl+S");
    AppendMenuW(hFile, MF_STRING, IDM_FILE_SAVEAS, L"Save &As...");
    AppendMenuW(hFile, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(hFile, MF_STRING, IDM_FILE_EXIT, L"E&xit");

    HMENU hEditMenu = CreatePopupMenu();
    AppendMenuW(hEditMenu, MF_STRING, IDM_EDIT_UNDO, L"&Undo\tCtrl+Z");
    AppendMenuW(hEditMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(hEditMenu, MF_STRING, IDM_EDIT_CUT, L"Cu&t\tCtrl+X");
    AppendMenuW(hEditMenu, MF_STRING, IDM_EDIT_COPY, L"&Copy\tCtrl+C");
    AppendMenuW(hEditMenu, MF_STRING, IDM_EDIT_PASTE, L"&Paste\tCtrl+V");
    AppendMenuW(hEditMenu, MF_STRING, IDM_EDIT_DELETE, L"&Delete\tDel");
    AppendMenuW(hEditMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(hEditMenu, MF_STRING, IDM_EDIT_SELECTALL, L"Select &All\tCtrl+A");

    HMENU hOps = CreatePopupMenu();
    AppendMenuW(hOps, MF_STRING, IDM_OPS_DELETE, L"&Delete File...");
    AppendMenuW(hOps, MF_STRING, IDM_OPS_RENAME, L"&Rename File...");
    AppendMenuW(hOps, MF_STRING, IDM_OPS_COPY, L"&Copy File...");
    AppendMenuW(hOps, MF_STRING, IDM_OPS_MOVE, L"&Move File...");
    AppendMenuW(hOps, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(hOps, MF_STRING, IDM_OPS_INFO, L"File &Info / Properties...");
    AppendMenuW(hOps, MF_STRING, IDM_OPS_TOGGLE_RO, L"Toggle &Read-Only...");

    HMENU hTools = CreatePopupMenu();
    AppendMenuW(hTools, MF_STRING | MF_CHECKED, IDM_TOOLS_AUTOSAVE, L"&Auto-Save (15s)");
    AppendMenuW(hTools, MF_STRING, IDM_TOOLS_OPEN_LOG, L"View OS &Log (notepad_os.log)");

    HMENU hHelp = CreatePopupMenu();
    AppendMenuW(hHelp, MF_STRING, IDM_HELP_ABOUT, L"&About");

    AppendMenuW(hMenuBar, MF_POPUP, reinterpret_cast<UINT_PTR>(hFile), L"&File");
    AppendMenuW(hMenuBar, MF_POPUP, reinterpret_cast<UINT_PTR>(hEditMenu), L"&Edit");
    AppendMenuW(hMenuBar, MF_POPUP, reinterpret_cast<UINT_PTR>(hOps), L"File &Ops");
    AppendMenuW(hMenuBar, MF_POPUP, reinterpret_cast<UINT_PTR>(hTools), L"&Tools");
    AppendMenuW(hMenuBar, MF_POPUP, reinterpret_cast<UINT_PTR>(hHelp), L"&Help");
}

void MainWindow::createControls() {
    hEdit = CreateWindowExW(
        WS_EX_CLIENTEDGE, L"EDIT", L"",
        WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL |
            ES_MULTILINE | ES_AUTOVSCROLL | ES_AUTOHSCROLL | ES_NOHIDESEL,
        0, 0, 100, 100, hwnd, reinterpret_cast<HMENU>(IDC_MAIN_EDIT), hInstance, nullptr);
    SendMessageW(hEdit, WM_SETFONT, reinterpret_cast<WPARAM>(hFont), TRUE);
    SendMessageW(hEdit, EM_SETLIMITTEXT, 0, 0);

    hLogEdit = CreateWindowExW(
        WS_EX_CLIENTEDGE, L"EDIT", L"",
        WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL |
            ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY,
        0, 0, 100, 100, hwnd, reinterpret_cast<HMENU>(IDC_LOG_EDIT), hInstance, nullptr);
    SendMessageW(hLogEdit, WM_SETFONT, reinterpret_cast<WPARAM>(GetStockObject(DEFAULT_GUI_FONT)), TRUE);

    hStatusBar = CreateWindowExW(
        0, STATUSCLASSNAMEW, nullptr, WS_CHILD | WS_VISIBLE | SBARS_SIZEGRIP,
        0, 0, 0, 0, hwnd, reinterpret_cast<HMENU>(IDC_STATUSBAR), hInstance, nullptr);
}

void MainWindow::layoutChildren() {
    if (!hwnd || !hEdit || !hLogEdit || !hStatusBar) return;
    SendMessageW(hStatusBar, WM_SIZE, 0, 0);

    RECT rcClient{}, rcStatus{};
    GetClientRect(hwnd, &rcClient);
    GetWindowRect(hStatusBar, &rcStatus);

    int w = rcClient.right - rcClient.left;
    int availH = (rcClient.bottom - rcClient.top) - (rcStatus.bottom - rcStatus.top);
    int logH = 120;
    int editH = (availH > logH + 80) ? (availH - logH) : (availH / 2);

    MoveWindow(hEdit, 0, 0, w, editH, TRUE);
    MoveWindow(hLogEdit, 0, editH, w, availH - editH, TRUE);

    int parts[4] = {w * 20 / 100, w * 52 / 100, w * 78 / 100, -1};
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
    return self ? self->handleMessage(msg, wParam, lParam) : DefWindowProcW(hWnd, msg, wParam, lParam);
}

LRESULT MainWindow::handleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_SIZE:
        layoutChildren();
        return 0;
    case WM_SETFOCUS:
        if (hEdit) SetFocus(hEdit);
        return 0;
    case WM_APP_AUTOSAVE_DONE:
        updateTitleAndStatus(L"Auto-Saved");
        return 0;
    case WM_APP_NEW_LOG:
        appendPendingLogs();
        return 0;
    case WM_COMMAND:
        if (LOWORD(wParam) == IDC_MAIN_EDIT && HIWORD(wParam) == EN_CHANGE && !isProgrammaticEdit) {
            std::wstring now = getEditTextWide();
            if (now != lastEditSnapshot) {
                undoStack.push_back(lastEditSnapshot);
                if (undoStack.size() > 100) undoStack.erase(undoStack.begin());
                lastEditSnapshot = now;
            }
            docState.updateContentFromUI(StringUtils::wideToUtf8(now));
            updateTitleAndStatus();
            return 0;
        }
        switch (LOWORD(wParam)) {
        case IDM_FILE_NEW: actionNewFile(); return 0;
        case IDM_FILE_OPEN: actionOpenFile(); return 0;
        case IDM_FILE_SAVE: actionSaveFile(); return 0;
        case IDM_FILE_SAVEAS: actionSaveAsFile(); return 0;
        case IDM_FILE_EXIT: PostMessageW(hwnd, WM_CLOSE, 0, 0); return 0;

        case IDM_EDIT_UNDO: actionUndo(); return 0;
        case IDM_EDIT_CUT: SendMessageW(hEdit, WM_CUT, 0, 0); return 0;
        case IDM_EDIT_COPY: SendMessageW(hEdit, WM_COPY, 0, 0); return 0;
        case IDM_EDIT_PASTE: SendMessageW(hEdit, WM_PASTE, 0, 0); return 0;
        case IDM_EDIT_DELETE: SendMessageW(hEdit, WM_CLEAR, 0, 0); return 0;
        case IDM_EDIT_SELECTALL: SendMessageW(hEdit, EM_SETSEL, 0, -1); return 0;

        case IDM_OPS_DELETE: actionDeleteFile(); return 0;
        case IDM_OPS_RENAME: actionRenameFile(); return 0;
        case IDM_OPS_COPY: actionCopyFile(); return 0;
        case IDM_OPS_MOVE: actionMoveFile(); return 0;
        case IDM_OPS_INFO: actionShowFileInfo(); return 0;
        case IDM_OPS_TOGGLE_RO: actionToggleReadOnly(); return 0;

        case IDM_TOOLS_AUTOSAVE: actionToggleAutoSave(); return 0;
        case IDM_TOOLS_OPEN_LOG: actionOpenLogFile(); return 0;
        case IDM_HELP_ABOUT:
            MessageBoxW(hwnd,
                        L"Mini Notepad - Operating Systems Project (C++17 + Win32 API)\n"
                        L"Sana'a University - Faculty of Computer & IT\n"
                        L"Uses: CreateFileW, ReadFile, WriteFile, DeleteFileW,\n"
                        L"MoveFileExW, CopyFileW, GetFileAttributesW, std::thread",
                        L"About", MB_OK | MB_ICONINFORMATION);
            return 0;
        }
        break;
    case WM_CLOSE:
        if (!confirmDiscardIfDirty()) return 0;
        logger.setUiNotifyWindow(nullptr, 0);
        autoSave.stop();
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
    lastEditSnapshot = text;
    undoStack.clear();
}

void MainWindow::updateTitleAndStatus(const std::wstring& badge) {
    SetWindowTextW(hwnd, docState.getDisplayTitle().c_str());

    DWORD selStart = 0, selEnd = 0;
    SendMessageW(hEdit, EM_GETSEL, reinterpret_cast<WPARAM>(&selStart), reinterpret_cast<LPARAM>(&selEnd));
    TextStats st = DocumentState::computeStats(getEditTextWide(), selEnd);

    std::wstring p0 = L"Ln " + std::to_wstring(st.currentLine) + L", Col " + std::to_wstring(st.currentColumn);
    std::wstring p1 = L"Words: " + std::to_wstring(st.words) + L" | Chars: " + std::to_wstring(st.characters);
    std::wstring p2 = docState.isDirty() ? L"Modified*" : L"Saved";
    if (!badge.empty()) p2 += L" (" + badge + L")";
    std::wstring p3 = docState.isReadOnly() ? L"[Read-Only]" : L"[Writable]";

    SendMessageW(hStatusBar, SB_SETTEXTW, 0, reinterpret_cast<LPARAM>(p0.c_str()));
    SendMessageW(hStatusBar, SB_SETTEXTW, 1, reinterpret_cast<LPARAM>(p1.c_str()));
    SendMessageW(hStatusBar, SB_SETTEXTW, 2, reinterpret_cast<LPARAM>(p2.c_str()));
    SendMessageW(hStatusBar, SB_SETTEXTW, 3, reinterpret_cast<LPARAM>(p3.c_str()));
}

void MainWindow::appendPendingLogs() {
    if (!hLogEdit) return;
    std::vector<std::wstring> lines = logger.consumePendingUiLines();
    if (lines.empty()) return;

    std::wstring combined;
    for (const auto& l : lines) combined += l;

    int len = GetWindowTextLengthW(hLogEdit);
    SendMessageW(hLogEdit, EM_SETSEL, len, len);
    SendMessageW(hLogEdit, EM_REPLACESEL, FALSE, reinterpret_cast<LPARAM>(combined.c_str()));
}

bool MainWindow::confirmDiscardIfDirty() {
    if (!docState.isDirty()) return true;
    int ans = MessageBoxW(
        hwnd,
        L"توجد تعديلات لم يتم حفظها. هل تريد حفظ الملف قبل الإغلاق؟\n\n"
        L"Unsaved changes exist. Save before closing?",
        L"Unsaved Changes", MB_YESNOCANCEL | MB_ICONWARNING);
    if (ans == IDCANCEL) return false;
    if (ans == IDYES) return actionSaveFile();
    return true;
}

void MainWindow::actionNewFile() {
    if (!confirmDiscardIfDirty()) return;
    docState.resetToNew();
    setEditTextSafely(L"");
    updateTitleAndStatus();
}

void MainWindow::actionOpenFile(const std::wstring& preselectedPath) {
    if (preselectedPath.empty() && !confirmDiscardIfDirty()) return;
    std::wstring path = preselectedPath;
    if (path.empty() && !pickOpenPath(path, L"Open Text File")) return;

    std::string utf8;
    bool isRO = false;
    OperationResult res = fileManager.readTextFile(path, utf8, isRO);
    if (!res.success) {
        MessageBoxW(hwnd, res.message.c_str(), res.apiName.c_str(), MB_OK | MB_ICONERROR);
        return;
    }

    std::wstring wide = StringUtils::normalizeToCRLF(StringUtils::utf8ToWide(utf8));
    docState.setLoadedDocument(path, StringUtils::wideToUtf8(wide), isRO);
    setEditTextSafely(wide);
    updateTitleAndStatus();

    if (isRO) {
        MessageBoxW(hwnd, L"This file is Read-Only. Use 'Save As' to save changes.",
                    L"Read-Only File", MB_OK | MB_ICONINFORMATION);
    }
}

bool MainWindow::actionSaveFile() {
    std::wstring path = docState.getCurrentPath();
    if (path.empty()) return actionSaveAsFile();

    std::string utf8 = StringUtils::wideToUtf8(getEditTextWide());
    OperationResult res = fileManager.writeTextFile(path, utf8);
    if (!res.success) {
        MessageBoxW(hwnd, res.message.c_str(), res.apiName.c_str(), MB_OK | MB_ICONERROR);
        return false;
    }
    docState.markSaved(path, false);
    updateTitleAndStatus();
    return true;
}

bool MainWindow::actionSaveAsFile() {
    std::wstring target;
    if (!pickSavePath(target, L"Save File As", L"untitled.txt")) return false;
    target = StringUtils::ensureTxtExtension(target);

    std::string utf8 = StringUtils::wideToUtf8(getEditTextWide());
    OperationResult res = fileManager.writeTextFile(target, utf8);
    if (!res.success) {
        MessageBoxW(hwnd, res.message.c_str(), res.apiName.c_str(), MB_OK | MB_ICONERROR);
        return false;
    }
    docState.markSaved(target, false);
    updateTitleAndStatus();
    return true;
}

void MainWindow::actionDeleteFile() {
    std::wstring target;
    if (!pickOpenPath(target, L"Select File to Delete")) return;
    if (MessageBoxW(hwnd, (L"Delete permanently?\n" + target).c_str(),
                    L"Confirm Delete", MB_YESNO | MB_ICONWARNING) != IDYES) return;

    OperationResult res = fileManager.deleteFile(target);
    if (!res.success) {
        MessageBoxW(hwnd, res.message.c_str(), res.apiName.c_str(), MB_OK | MB_ICONERROR);
        return;
    }
    if (target == docState.getCurrentPath()) {
        docState.resetToNew();
        setEditTextSafely(L"");
        updateTitleAndStatus();
    }
    MessageBoxW(hwnd, res.message.c_str(), L"Delete File", MB_OK | MB_ICONINFORMATION);
}

void MainWindow::actionRenameFile() {
    std::wstring target;
    if (!pickOpenPath(target, L"Select File to Rename")) return;

    std::wstring newName;
    if (!askNewNameDialog(hwnd, hInstance, StringUtils::getFileNamePart(target), newName)) return;

    std::wstring newPath;
    OperationResult res = fileManager.renameFile(target, newName, newPath);
    if (!res.success) {
        MessageBoxW(hwnd, res.message.c_str(), res.apiName.c_str(), MB_OK | MB_ICONERROR);
        return;
    }
    if (target == docState.getCurrentPath()) {
        docState.setCurrentPath(newPath);
        updateTitleAndStatus();
    }
    MessageBoxW(hwnd, res.message.c_str(), L"Rename File", MB_OK | MB_ICONINFORMATION);
}

void MainWindow::actionCopyFile() {
    std::wstring src, dst;
    if (!pickOpenPath(src, L"Select File to Copy")) return;
    if (!pickSavePath(dst, L"Save Copy As", StringUtils::getFileNamePart(src))) return;

    OperationResult res = fileManager.copyFile(src, dst);
    MessageBoxW(hwnd, res.message.c_str(), L"Copy File",
                MB_OK | (res.success ? MB_ICONINFORMATION : MB_ICONERROR));
}

void MainWindow::actionMoveFile() {
    std::wstring src, dst;
    if (!pickOpenPath(src, L"Select File to Move")) return;
    if (!pickSavePath(dst, L"Move File To", StringUtils::getFileNamePart(src))) return;

    OperationResult res = fileManager.moveFile(src, dst);
    if (res.success && src == docState.getCurrentPath()) {
        docState.setCurrentPath(dst);
        updateTitleAndStatus();
    }
    MessageBoxW(hwnd, res.message.c_str(), L"Move File",
                MB_OK | (res.success ? MB_ICONINFORMATION : MB_ICONERROR));
}

void MainWindow::actionShowFileInfo() {
    std::wstring path = docState.getCurrentPath();
    if (path.empty() && !pickOpenPath(path, L"Select File for Info")) return;

    FileMetadata m = fileManager.getFileInfo(path);
    if (!m.exists) {
        MessageBoxW(hwnd, L"File not found.", L"File Info", MB_OK | MB_ICONERROR);
        return;
    }
    std::wostringstream oss;
    oss << L"Name: " << m.fileName << L"\n"
        << L"Full Path: " << m.fullPath << L"\n"
        << L"Extension: " << m.extension << L"\n"
        << L"Size: " << m.sizeBytes << L" bytes\n"
        << L"Last Modified: " << m.lastModified << L"\n"
        << L"Status: " << (m.isReadOnly ? L"Read-Only" : L"Writable");
    MessageBoxW(hwnd, oss.str().c_str(), L"File Properties", MB_OK | MB_ICONINFORMATION);
}

void MainWindow::actionToggleReadOnly() {
    std::wstring path = docState.getCurrentPath();
    if (path.empty() && !pickOpenPath(path, L"Select File")) return;

    FileMetadata m = fileManager.getFileInfo(path);
    if (!m.exists) return;

    OperationResult res = fileManager.setReadOnly(path, !m.isReadOnly);
    if (res.success && path == docState.getCurrentPath()) {
        docState.setReadOnlyFlag(!m.isReadOnly);
        updateTitleAndStatus();
    }
    MessageBoxW(hwnd, res.message.c_str(), L"Permissions",
                MB_OK | (res.success ? MB_ICONINFORMATION : MB_ICONERROR));
}

void MainWindow::actionToggleAutoSave() {
    bool next = !autoSave.isEnabled();
    autoSave.setEnabled(next);
    CheckMenuItem(hMenuBar, IDM_TOOLS_AUTOSAVE, MF_BYCOMMAND | (next ? MF_CHECKED : MF_UNCHECKED));
}

void MainWindow::actionOpenLogFile() {
    actionOpenFile(logger.getLogFilePath());
}

void MainWindow::actionUndo() {
    if (undoStack.empty()) return;
    std::wstring prev = undoStack.back();
    undoStack.pop_back();
    isProgrammaticEdit = true;
    SetWindowTextW(hEdit, prev.c_str());
    isProgrammaticEdit = false;
    lastEditSnapshot = prev;
    SendMessageW(hEdit, EM_SETSEL, static_cast<WPARAM>(prev.size()), static_cast<LPARAM>(prev.size()));
    docState.updateContentFromUI(StringUtils::wideToUtf8(prev));
    updateTitleAndStatus();
}

bool MainWindow::pickOpenPath(std::wstring& outPath, const wchar_t* title) {
    wchar_t buf[MAX_PATH] = {};
    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hwnd;
    ofn.lpstrFilter = L"Text Files (*.txt)\0*.txt\0All Files (*.*)\0*.*\0";
    ofn.lpstrFile = buf;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrTitle = title;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST | OFN_HIDEREADONLY;
    if (GetOpenFileNameW(&ofn)) {
        outPath = buf;
        return true;
    }
    return false;
}

bool MainWindow::pickSavePath(std::wstring& outPath, const wchar_t* title, const std::wstring& defName) {
    wchar_t buf[MAX_PATH] = {};
    lstrcpynW(buf, defName.c_str(), MAX_PATH);
    OPENFILENAMEW ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = hwnd;
    ofn.lpstrFilter = L"Text Files (*.txt)\0*.txt\0All Files (*.*)\0*.*\0";
    ofn.lpstrFile = buf;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrDefExt = L"txt";
    ofn.lpstrTitle = title;
    ofn.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST;
    if (GetSaveFileNameW(&ofn)) {
        outPath = buf;
        return true;
    }
    return false;
}
