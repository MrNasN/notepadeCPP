#pragma once         // include this once only
#include <string>    // needed for std::
#include <windows.h> // needed for DWORD

// this is will be like a small environment to store the names of the variables to avoid conflicts
namespace StringUtils
{

    // convert from and to utf8 and wide
    std::wstring utf8ToWide(const std::string &utf8);
    std::string wideToUtf8(const std::wstring &wide);

    std::wstring ensureTxtExtension(const std::wstring &path); // appends the file if the user didn't type the extention of the file

    // these will split the path of the file as folder name and the file name and the file extention
    std::wstring getDirectoryPart(const std::wstring &fullPath);
    std::wstring getFileNamePart(const std::wstring &fullPath);
    std::wstring getExtensionPart(const std::wstring &fullPath);

    std::wstring formatWindowsError(DWORD errorCode);       // this will translate the win errors numbers to a readable string for humans same thing in the db errors codes and severity 0-25
    std::wstring normalizeToCRLF(const std::wstring &text); // and this will convert the endon lines to win because they are considered Linux ones  "windows on linux"
    std::wstring trim(const std::wstring &s);               // strips extra space from the begining and the end of the text entered from the user
    std::wstring getExecutableDirectory();                  // this will locate the folder containing the file u r using
}