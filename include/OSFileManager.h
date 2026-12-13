#pragma once
#include "Types.h"
#include "OSLogger.h"

class OSFileManager {
public:
    explicit OSFileManager(OSLogger& loggerRef);

    OperationResult readTextFile(const std::wstring& path,
                                 std::string& outUtf8,
                                 bool& outIsReadOnly);

    OperationResult writeTextFile(const std::wstring& path,
                                  const std::string& utf8Content);

    OperationResult deleteFile(const std::wstring& path);
    OperationResult renameFile(const std::wstring& oldPath,
                               const std::wstring& newNameOnly,
                               std::wstring& outNewPath);
    OperationResult copyFile(const std::wstring& srcPath, const std::wstring& dstPath);
    OperationResult moveFile(const std::wstring& srcPath, const std::wstring& dstPath);

    FileMetadata getFileInfo(const std::wstring& path);
    OperationResult setReadOnly(const std::wstring& path, bool readOnly);

private:
    OSLogger& logger;
    OperationResult makeError(const std::wstring& apiName, DWORD errCode, const std::wstring& context);
};
