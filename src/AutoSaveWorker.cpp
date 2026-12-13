#include "AutoSaveWorker.h"
#include <chrono>

AutoSaveWorker::AutoSaveWorker(DocumentState& doc,
                               OSFileManager& fm,
                               OSLogger& log,
                               const std::wstring& fallbackDir)
    : docState(doc), fileManager(fm), logger(log), recoveryDir(fallbackDir) {}

AutoSaveWorker::~AutoSaveWorker() {
    stop();
}

void AutoSaveWorker::start(HWND hMainWnd, UINT notifyMessageId) {
    if (workerThread.joinable()) return;
    notifyHwnd = hMainWnd;
    notifyMsg = notifyMessageId;
    stopRequested = false;
    workerThread = std::thread(&AutoSaveWorker::runLoop, this);
    logger.log(L"INFO", L"std::thread", L"Auto-Save thread started.");
}

void AutoSaveWorker::stop() {
    stopRequested = true;
    cv.notify_all();
    if (workerThread.joinable()) {
        workerThread.join();
        logger.log(L"INFO", L"std::thread::join", L"Auto-Save thread stopped.");
    }
}

void AutoSaveWorker::setEnabled(bool on) {
    enabled = on;
}

bool AutoSaveWorker::isEnabled() const {
    return enabled.load();
}

void AutoSaveWorker::setIntervalSeconds(int seconds) {
    if (seconds >= 5) intervalSeconds = seconds;
}

void AutoSaveWorker::runLoop() {
    while (!stopRequested.load()) {
        std::unique_lock<std::mutex> lock(cvMutex);
        cv.wait_for(lock, std::chrono::seconds(intervalSeconds.load()),
                    [this]() { return stopRequested.load(); });
        lock.unlock();

        if (stopRequested.load() || !enabled.load()) continue;

        std::wstring path;
        std::string content;
        bool isReadOnly = false;
        bool shouldSave = false;
        docState.getSnapshotForAutoSave(path, content, isReadOnly, shouldSave);
        if (!shouldSave) continue;

        std::wstring target = (path.empty() || isReadOnly)
                                  ? (recoveryDir + L"\\autosave_untitled.tmp")
                                  : (path + L".autosave");

        if (fileManager.writeTextFile(target, content).success) {
            docState.clearAutoSaveFlag();
            logger.log(L"INFO", L"AutoSaveThread", L"Saved: " + target);
            if (notifyHwnd && notifyMsg) {
                PostMessageW(notifyHwnd, notifyMsg, 0, 0);
            }
        }
    }
}
