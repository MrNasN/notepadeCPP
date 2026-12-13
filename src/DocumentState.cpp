#include "DocumentState.h"
#include "StringUtils.h"
#include <cwctype>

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
    std::wstring name = currentPath.empty() ? L"Untitled" : StringUtils::getFileNamePart(currentPath);
    if (dirty) name = L"*" + name;
    if (readOnly) name += L" [Read-Only]";
    return name + L" - nasrallah Notepad With C++";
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
    size_t limit = (caretPos <= text.size()) ? caretPos : text.size();

    for (size_t i = 0; i < text.size(); ++i) {
        wchar_t ch = text[i];
        if (i < limit) {
            if (ch == L'\n') {
                stats.currentLine++;
                stats.currentColumn = 1;
            } else if (ch != L'\r') {
                stats.currentColumn++;
            }
        }
        if (ch == L'\r') continue;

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
