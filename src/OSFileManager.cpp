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
        return makeError(L"GetFileAttributesW", GetLastError(), path);
    }
    outIsReadOnly = (attrs & FILE_ATTRIBUTE_READONLY) != 0;

    HANDLE hFile = CreateFileW(
        path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
        nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) {
        return makeError(L"CreateFileW(READ)", GetLastError(), path);
    }

    LARGE_INTEGER fileSize{};
    if (!GetFileSizeEx(hFile, &fileSize)) {
        DWORD err = GetLastError();
        CloseHandle(hFile);
        return makeError(L"GetFileSizeEx", err, path);
    }

    outUtf8.resize(static_cast<size_t>(fileSize.QuadPart));
    DWORD bytesRead = 0;
    if (fileSize.QuadPart > 0) {
        if (!ReadFile(hFile, &outUtf8[0], static_cast<DWORD>(fileSize.QuadPart), &bytesRead, nullptr)) {
            DWORD err = GetLastError();
            CloseHandle(hFile);
            outUtf8.clear();
            return makeError(L"ReadFile", err, path);
        }
        outUtf8.resize(bytesRead);
    }
    CloseHandle(hFile);

    OperationResult res;
    res.success = true;
    res.apiName = L"ReadFile";
    res.bytesTransferred = bytesRead;
    res.message = L"File opened successfully.";
    logger.log(L"INFO", L"CreateFileW+ReadFile", path + L" | bytes=" + std::to_wstring(bytesRead));
    return res;
}

OperationResult OSFileManager::writeTextFile(const std::wstring& path,
                                             const std::string& utf8Content) {
    DWORD attrs = GetFileAttributesW(path.c_str());
    if (attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_READONLY) != 0) {
        OperationResult res;
        res.success = false;
        res.osErrorCode = ERROR_ACCESS_DENIED;
        res.apiName = L"GetFileAttributesW";
        res.message = L"File is Read-Only (Error Code: 5). Use 'Save As' or remove Read-Only.";
        logger.log(L"WARN", L"WriteBlocked(ReadOnly)", path);
        return res;
    }

    HANDLE hFile = CreateFileW(
        path.c_str(), GENERIC_WRITE, 0,
        nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (hFile == INVALID_HANDLE_VALUE) {
        return makeError(L"CreateFileW(WRITE)", GetLastError(), path);
    }

    DWORD bytesWritten = 0;
    if (!utf8Content.empty()) {
        if (!WriteFile(hFile, utf8Content.data(),
                       static_cast<DWORD>(utf8Content.size()), &bytesWritten, nullptr)) {
            DWORD err = GetLastError();
            CloseHandle(hFile);
            return makeError(L"WriteFile", err, path);
        }
    }

    FlushFileBuffers(hFile);
    CloseHandle(hFile);

    OperationResult res;
    res.success = true;
    res.apiName = L"WriteFile";
    res.bytesTransferred = bytesWritten;
    res.message = L"File saved successfully.";
    logger.log(L"INFO", L"CreateFileW+WriteFile", path + L" | bytes=" + std::to_wstring(bytesWritten));
    return res;
}

OperationResult OSFileManager::deleteFile(const std::wstring& path) {
    if (!DeleteFileW(path.c_str())) {
        return makeError(L"DeleteFileW", GetLastError(), path);
    }
    OperationResult res;
    res.success = true;
    res.apiName = L"DeleteFileW";
    res.message = L"File deleted successfully.";
    logger.log(L"INFO", L"DeleteFileW", L"Deleted: " + path);
    return res;
}

OperationResult OSFileManager::renameFile(const std::wstring& oldPath,
                                          const std::wstring& newNameOnly,
                                          std::wstring& outNewPath) {
    std::wstring cleanName = StringUtils::trim(newNameOnly);
    if (cleanName.empty() ||
        cleanName.find(L'\\') != std::wstring::npos ||
        cleanName.find(L'/') != std::wstring::npos) {
        return makeError(L"RenameCheck", ERROR_INVALID_NAME, cleanName);
    }

    std::wstring dir = StringUtils::getDirectoryPart(oldPath);
    outNewPath = dir.empty() ? cleanName : (dir + L"\\" + cleanName);

    if (GetFileAttributesW(outNewPath.c_str()) != INVALID_FILE_ATTRIBUTES) {
        OperationResult res;
        res.success = false;
        res.osErrorCode = ERROR_FILE_EXISTS;
        res.apiName = L"GetFileAttributesW";
        res.message = L"A file named '" + cleanName + L"' already exists.";
        logger.log(L"WARN", L"RenameDuplicateCheck", outNewPath);
        return res;
    }

    if (!MoveFileExW(oldPath.c_str(), outNewPath.c_str(), 0)) {
        return makeError(L"MoveFileExW", GetLastError(), oldPath + L" -> " + outNewPath);
    }

    OperationResult res;
    res.success = true;
    res.apiName = L"MoveFileExW";
    res.message = L"File renamed to: " + cleanName;
    logger.log(L"INFO", L"MoveFileExW(Rename)", oldPath + L" -> " + outNewPath);
    return res;
}

OperationResult OSFileManager::copyFile(const std::wstring& srcPath, const std::wstring& dstPath) {
    if (!CopyFileW(srcPath.c_str(), dstPath.c_str(), FALSE)) {
        return makeError(L"CopyFileW", GetLastError(), srcPath + L" -> " + dstPath);
    }
    OperationResult res;
    res.success = true;
    res.apiName = L"CopyFileW";
    res.message = L"File copied successfully.";
    logger.log(L"INFO", L"CopyFileW", srcPath + L" -> " + dstPath);
    return res;
}

OperationResult OSFileManager::moveFile(const std::wstring& srcPath, const std::wstring& dstPath) {
    if (!MoveFileExW(srcPath.c_str(), dstPath.c_str(),
                     MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING)) {
        return makeError(L"MoveFileExW", GetLastError(), srcPath + L" -> " + dstPath);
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
    DWORD attrs = GetFileAttributesW(path.c_str());
    if (attrs == INVALID_FILE_ATTRIBUTES) {
        return meta;
    }

    wchar_t fullBuf[MAX_PATH] = {};
    DWORD len = GetFullPathNameW(path.c_str(), MAX_PATH, fullBuf, nullptr);
    meta.fullPath = (len > 0) ? std::wstring(fullBuf, len) : path;
    meta.fileName = StringUtils::getFileNamePart(meta.fullPath);
    meta.extension = StringUtils::getExtensionPart(meta.fullPath);
    if (meta.extension.empty()) meta.extension = L"(none)";

    meta.exists = true;
    meta.rawAttributes = attrs;
    meta.isReadOnly = (attrs & FILE_ATTRIBUTE_READONLY) != 0;
    meta.isHidden = (attrs & FILE_ATTRIBUTE_HIDDEN) != 0;
    meta.isDirectory = (attrs & FILE_ATTRIBUTE_DIRECTORY) != 0;

    HANDLE hFile = CreateFileW(
        meta.fullPath.c_str(), GENERIC_READ,
        FILE_SHARE_READ | FILE_SHARE_WRITE,
        nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);

    if (hFile != INVALID_HANDLE_VALUE) {
        LARGE_INTEGER size{};
        if (GetFileSizeEx(hFile, &size)) {
            meta.sizeBytes = static_cast<uint64_t>(size.QuadPart);
        }
        FILETIME ftWrite{};
        if (GetFileTime(hFile, nullptr, nullptr, &ftWrite)) {
            SYSTEMTIME utc{}, local{};
            if (FileTimeToSystemTime(&ftWrite, &utc) &&
                SystemTimeToTzSpecificLocalTime(nullptr, &utc, &local)) {
                std::wostringstream oss;
                oss << std::setw(4) << std::setfill(L'0') << local.wYear << L"-"
                    << std::setw(2) << std::setfill(L'0') << local.wMonth << L"-"
                    << std::setw(2) << std::setfill(L'0') << local.wDay << L" "
                    << std::setw(2) << std::setfill(L'0') << local.wHour << L":"
                    << std::setw(2) << std::setfill(L'0') << local.wMinute << L":"
                    << std::setw(2) << std::setfill(L'0') << local.wSecond;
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
    logger.log(L"INFO", L"SetFileAttributesW", path + (readOnly ? L" -> READONLY" : L" -> WRITABLE"));
    return res;
}
