#include "StringUtils.h"
#include <cwctype>

namespace StringUtils
{

    std::wstring utf8ToWide(const std::string &utf8)
    {
        if (utf8.empty())
        {
            return L"";
        }

        int needed = MultiByteToWideChar(
            CP_UTF8,
            0,
            utf8.c_str(),
            static_cast<int>(utf8.size()),
            nullptr,
            0);

        if (needed <= 0)
        {
            return L"";
        }

        std::wstring result(static_cast<size_t>(needed), L'\0');

        MultiByteToWideChar(
            CP_UTF8,
            0,
            utf8.c_str(),
            static_cast<int>(utf8.size()),
            &result[0],
            needed);

        return result;
    }

    std::string wideToUtf8(const std::wstring &wide)
    {
        if (wide.empty())
        {
            return "";
        }

        int needed = WideCharToMultiByte(
            CP_UTF8,
            0,
            wide.c_str(),
            static_cast<int>(wide.size()),
            nullptr,
            0,
            nullptr,
            nullptr);

        if (needed <= 0)
        {
            return "";
        }

        std::string result(static_cast<size_t>(needed), '\0');

        WideCharToMultiByte(
            CP_UTF8,
            0,
            wide.c_str(),
            static_cast<int>(wide.size()),
            &result[0],
            needed,
            nullptr,
            nullptr);

        return result;
    }

    std::wstring getDirectoryPart(const std::wstring &fullPath)
    {
        size_t pos = fullPath.find_last_of(L"\\/");

        if (pos == std::wstring::npos)
        {
            return L"";
        }

        return fullPath.substr(0, pos);
    }

    std::wstring getFileNamePart(const std::wstring &fullPath)
    {
        size_t pos = fullPath.find_last_of(L"\\/");

        if (pos == std::wstring::npos)
        {
            return fullPath;
        }

        return fullPath.substr(pos + 1);
    }

    std::wstring getExtensionPart(const std::wstring &fullPath)
    {
        std::wstring fileName = getFileNamePart(fullPath);
        size_t dotPos = fileName.find_last_of(L'.');

        if (dotPos == std::wstring::npos || dotPos == 0)
        {
            return L"";
        }

        return fileName.substr(dotPos);
    }

    std::wstring ensureTxtExtension(const std::wstring &path)
    {
        std::wstring trimmed = trim(path);

        if (trimmed.empty())
        {
            return L"";
        }

        std::wstring fileName = getFileNamePart(trimmed);
        size_t dotPos = fileName.find_last_of(L'.');

        if (dotPos == std::wstring::npos)
        {
            return trimmed + L".txt";
        }

        if (dotPos == fileName.size() - 1)
        {
            return trimmed + L"txt";
        }

        return trimmed;
    }

    std::wstring formatWindowsError(DWORD errorCode)
    {
        LPWSTR rawBuffer = nullptr;

        DWORD flags = FORMAT_MESSAGE_ALLOCATE_BUFFER |
                      FORMAT_MESSAGE_FROM_SYSTEM |
                      FORMAT_MESSAGE_IGNORE_INSERTS;

        DWORD length = FormatMessageW(
            flags,
            nullptr,
            errorCode,
            MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
            reinterpret_cast<LPWSTR>(&rawBuffer),
            0,
            nullptr);

        std::wstring message;

        if (length > 0 && rawBuffer != nullptr)
        {
            message.assign(rawBuffer, length);

            while (!message.empty() &&
                   (message.back() == L'\r' ||
                    message.back() == L'\n' ||
                    message.back() == L' '))
            {
                message.pop_back();
            }

            LocalFree(rawBuffer);
        }
        else
        {
            message = L"Unknown Windows system error";
        }

        return message + L" (Error Code: " + std::to_wstring(errorCode) + L")";
    }

    std::wstring normalizeToCRLF(const std::wstring &text)
    {
        std::wstring out;
        out.reserve(text.size() + 32);

        for (size_t i = 0; i < text.size(); ++i)
        {
            if (text[i] == L'\r')
            {
                out.push_back(L'\r');

                if (i + 1 < text.size() && text[i + 1] == L'\n')
                {
                    out.push_back(L'\n');
                    ++i;
                }
                else
                {
                    out.push_back(L'\n');
                }
            }
            else if (text[i] == L'\n')
            {
                out.push_back(L'\r');
                out.push_back(L'\n');
            }
            else
            {
                out.push_back(text[i]);
            }
        }

        return out;
    }

    std::wstring trim(const std::wstring &s)
    {
        size_t start = 0;

        while (start < s.size() &&
               std::iswspace(static_cast<wint_t>(s[start])))
        {
            ++start;
        }

        size_t end = s.size();

        while (end > start &&
               std::iswspace(static_cast<wint_t>(s[end - 1])))
        {
            --end;
        }

        return s.substr(start, end - start);
    }

    std::wstring getExecutableDirectory()
    {
        wchar_t buffer[MAX_PATH] = {};
        DWORD len = GetModuleFileNameW(nullptr, buffer, MAX_PATH);

        if (len == 0)
        {
            return L".";
        }

        std::wstring dir = getDirectoryPart(std::wstring(buffer, len));
        return dir.empty() ? L"." : dir;
    }

} // understood nothing of this shit