#include "AutoSaveWorker.h"
#include "DocumentState.h"
#include "MainWindow.h"
#include "OSFileManager.h"
#include "OSLogger.h"
#include "StringUtils.h"
#include <commctrl.h>

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    INITCOMMONCONTROLSEX icc{sizeof(icc), ICC_BAR_CLASSES};
    InitCommonControlsEx(&icc);

    std::wstring appDir = StringUtils::getExecutableDirectory();
    OSLogger logger;
    logger.initialize(appDir + L"\\notepad_os.log");

    OSFileManager fileManager(logger);
    DocumentState docState;
    AutoSaveWorker autoSave(docState, fileManager, logger, appDir);

    MainWindow window(hInstance, docState, fileManager, logger, autoSave, appDir);
    if (!window.create(nCmdShow)) {
        MessageBoxW(nullptr, L"Failed to create window.", L"Error", MB_OK | MB_ICONERROR);
        return 1;
    }

    autoSave.start(window.getHwnd(), WM_APP_AUTOSAVE_DONE);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        if (!TranslateAcceleratorW(window.getHwnd(), window.getAccelTable(), &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    autoSave.stop();
    logger.close();
    return static_cast<int>(msg.wParam);
}
