#include "AutoSaveWorker.h"
#include "DocumentState.h"
#include "OSFileManager.h"
#include "OSLogger.h"
#include "StringUtils.h"
#include <iostream>

static void showResult(const OperationResult& res) {
    std::wcout << L"[" << (res.success ? L"OK" : L"FAIL") << L"] "
               << res.apiName << L": " << res.message << L"\n";
}

int main() {
    std::wstring dir = StringUtils::getExecutableDirectory();
    OSLogger logger;
    logger.initialize(dir + L"\\test_os.log");
    OSFileManager fm(logger);
    DocumentState doc;
    AutoSaveWorker worker(doc, fm, logger, dir);
    worker.setIntervalSeconds(5);

    std::wstring sample = StringUtils::ensureTxtExtension(dir + L"\\sample_test");
    std::wstring copied = dir + L"\\sample_copy.txt";
    std::wstring renamed = dir + L"\\sample_renamed.txt";

    showResult(fm.writeTextFile(sample, "Hello OS Project!\nLine 2."));

    std::string text;
    bool isRO = false;
    showResult(fm.readTextFile(sample, text, isRO));

    FileMetadata info = fm.getFileInfo(sample);
    std::wcout << L"Info -> " << info.fileName << L" | " << info.sizeBytes
               << L" bytes | " << info.extension << L" | " << info.lastModified << L"\n";

    showResult(fm.setReadOnly(sample, true));
    showResult(fm.writeTextFile(sample, "Blocked!"));
    showResult(fm.setReadOnly(sample, false));

    std::wstring outPath;
    showResult(fm.copyFile(sample, copied));
    showResult(fm.renameFile(sample, L"sample_copy.txt", outPath));
    showResult(fm.renameFile(sample, L"sample_renamed.txt", outPath));

    doc.setLoadedDocument(renamed, text, false);
    doc.updateContentFromUI("AutoSave test text");
    worker.start(nullptr, 0);
    Sleep(6000);
    worker.stop();

    showResult(fm.deleteFile(renamed));
    showResult(fm.deleteFile(renamed + L".autosave"));
    showResult(fm.deleteFile(copied));
    logger.close();
    return 0;
}
