#pragma once
#include <string>
#include <cstdint>
#include <cstddef>
#include <windows.h>

struct OperationResult
{
    bool success = false;
    DWORD osErrorCode = 0;      // for GetLastError()
    std::wstring apiName;       // to receive the API name from win32
    std::wstring message;       // to receive the error as string from win32
    DWORD bytesTransferred = 0; // byte counts
};

// for the basics info about the file
struct FileMetadata
{
    bool exists = false;       // created or not
    std::wstring fileName;     // name of the file
    std::wstring fullPath;     // path of the file
    std::wstring extension;    // extension of the file
    uint64_t sizeBytes = 0;    // size of the file in bytes
    std::wstring lastModified; // when the file was last modified
    bool isReadOnly = false;   // whether the file is read-only or not deaflault is false
    bool isHidden = false;     // whether the file is hodden or not
    bool isDirectory = false;  // is a folder or not
    DWORD rawAttributes = 0;   // did not understand what is for
};

// this is for the file status hopfully will be in the right buttom corner
struct TextStats
{
    size_t characters = 0;
    size_t words = 0;
    size_t lines = 1;
    size_t currentLine = 1;
    size_t currentColumn = 1;
};

// for logs
struct LogEntry
{
    std::wstring timestamp;
    DWORD threadId = 0;
    std::wstring level;
    std::wstring apiCall;
    std::wstring details;
};
