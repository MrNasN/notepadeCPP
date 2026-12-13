#pragma once
#include "AutoSaveWorker.h"
#include "DocumentState.h"
#include "OSFileManager.h"
#include "OSLogger.h"
#include <string>
#include <vector>

constexpr UINT WM_APP_AUTOSAVE_DONE = WM_APP + 1;
constexpr UINT WM_APP_NEW_LOG = WM_APP + 2;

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
    void layoutChildren();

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
    void actionToggleAutoSave();
    void actionOpenLogFile();
    void actionUndo();

    std::wstring getEditTextWide() const;
    void setEditTextSafely(const std::wstring& text);
    void updateTitleAndStatus(const std::wstring& badge = L"");
    void appendPendingLogs();
    bool pickOpenPath(std::wstring& outPath, const wchar_t* title);
    bool pickSavePath(std::wstring& outPath, const wchar_t* title, const std::wstring& defName);

    HINSTANCE hInstance = nullptr;
    HWND hwnd = nullptr;
    HWND hEdit = nullptr;
    HWND hLogEdit = nullptr;
    HWND hStatusBar = nullptr;
    HMENU hMenuBar = nullptr;
    HACCEL hAccel = nullptr;
    HFONT hFont = nullptr;

    bool isProgrammaticEdit = false;
    std::wstring appDir;
    std::wstring lastEditSnapshot;
    std::vector<std::wstring> undoStack;

    DocumentState& docState;
    OSFileManager& fileManager;
    OSLogger& logger;
    AutoSaveWorker& autoSave;
};
