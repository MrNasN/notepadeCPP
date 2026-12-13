#pragma once
#include "DocumentState.h"
#include "OSFileManager.h"
#include "OSLogger.h"
#include <atomic>
#include <condition_variable>
#include <mutex>
#include <thread>

class AutoSaveWorker
{
public:
    AutoSaveWorker(DocumentState &doc,
                   OSFileManager &fm,
                   OSLogger &log,
                   const std::wstring &fallbackDir);
    ~AutoSaveWorker();

    void start(HWND hMainWnd, UINT notifyMessageId);
    void stop();

    void setEnabled(bool on);
    bool isEnabled() const;
    void setIntervalSeconds(int seconds);

private:
    void runLoop();

    DocumentState &docState;
    OSFileManager &fileManager;
    OSLogger &logger;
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
