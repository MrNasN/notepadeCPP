#pragma once
#include "Types.h"
#include <mutex>
#include <string>

class DocumentState {
public:
    void resetToNew();
    void setLoadedDocument(const std::wstring& path, const std::string& utf8, bool isFileReadOnly);
    void updateContentFromUI(const std::string& newUtf8);
    void markSaved(const std::wstring& path, bool isFileReadOnly);
    void setCurrentPath(const std::wstring& path);
    void setReadOnlyFlag(bool isFileReadOnly);

    bool isDirty() const;
    bool isReadOnly() const;
    std::wstring getCurrentPath() const;
    std::wstring getDisplayTitle() const;

    void getSnapshotForAutoSave(std::wstring& outPath,
                                std::string& outContent,
                                bool& outIsReadOnly,
                                bool& outShouldSave) const;
    void clearAutoSaveFlag();

    static TextStats computeStats(const std::wstring& text, size_t caretPos = 0);

private:
    mutable std::mutex docMutex;
    std::wstring currentPath;
    std::string contentUtf8;
    bool dirty = false;
    bool readOnly = false;
    bool needsAutoSave = false;
};
