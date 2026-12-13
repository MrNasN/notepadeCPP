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
    std::vector<std::wstring> consumePendingUiLines();
    std::wstring getLogFilePath() const;
    void close();

private:
    HANDLE hLogFile = INVALID_HANDLE_VALUE;
    std::wstring filePath;
    mutable std::mutex logMutex;
    HWND notifyHwnd = nullptr;
    UINT notifyMsg = 0;
    std::vector<std::wstring> pendingUiLines;
};
