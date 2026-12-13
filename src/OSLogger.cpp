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

    std::wostringstream line;
    line << L"[" << std::setw(4) << std::setfill(L'0') << st.wYear << L"-"
         << std::setw(2) << std::setfill(L'0') << st.wMonth << L"-"
         << std::setw(2) << std::setfill(L'0') << st.wDay << L" "
         << std::setw(2) << std::setfill(L'0') << st.wHour << L":"
         << std::setw(2) << std::setfill(L'0') << st.wMinute << L":"
         << std::setw(2) << std::setfill(L'0') << st.wSecond << L"] "
         << L"[TID:" << GetCurrentThreadId() << L"] "
         << L"[" << level << L"] "
         << apiCall << L" | " << details << L"\r\n";

    std::wstring formatted = line.str();
    std::string utf8 = StringUtils::wideToUtf8(formatted);
    HWND targetWnd = nullptr;
    UINT targetMsg = 0;

    {
        std::lock_guard<std::mutex> lock(logMutex);
        if (hLogFile != INVALID_HANDLE_VALUE && !utf8.empty()) {
            DWORD written = 0;
            WriteFile(hLogFile, utf8.data(), static_cast<DWORD>(utf8.size()), &written, nullptr);
        }
        if (pendingUiLines.size() < 300) {
            pendingUiLines.push_back(formatted);
        }
        targetWnd = notifyHwnd;
        targetMsg = notifyMsg;
    }

    if (targetWnd && targetMsg) {
        PostMessageW(targetWnd, targetMsg, 0, 0);
    }
}

std::vector<std::wstring> OSLogger::consumePendingUiLines() {
    std::lock_guard<std::mutex> lock(logMutex);
    std::vector<std::wstring> out;
    out.swap(pendingUiLines);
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
