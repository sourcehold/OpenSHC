#include "../WindowAndDirectDraw.func.hpp"

#include "OpenSHC/Global.func.hpp"
#include "OpenSHC/string-literals.hpp"
#ifdef UNICODE
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"
#endif

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00467CC0
        // FUNCTION: STRONGHOLDCRUSADER 0x00467A90
        BOOLEnum WindowAndDirectDraw::createWindow(LPCSTR windowName, uint iconResource)
        {
            // The language versions are built with UNICODE: the class and the window get wide names.
            WNDCLASS wndClass;
            wndClass.lpfnWndProc = Global::WindowMsgProcessingFunc;
            wndClass.style = 0;
            wndClass.cbClsExtra = 0;
            wndClass.cbWndExtra = 0;
            wndClass.hInstance = this->hInstance_0xa8;
            wndClass.hIcon = LoadIcon(this->hInstance_0xa8, MAKEINTRESOURCE(iconResource));
            wndClass.hCursor = NULL;
            wndClass.hbrBackground = NULL;
            wndClass.lpszMenuName = NULL;
#ifdef UNICODE
            wndClass.lpszClassName = TEXT(S_FFWINCLASS_005A59C8);
#else
            // "FFwinClass"
            wndClass.lpszClassName = s_FFwinClass_005a59c8;
#endif
            if (!RegisterClass(&wndClass)) {
                return FALSE;
            }
#ifdef UNICODE
            WCHAR wideWindowName[200];
            DAT_WideCharMultiByteState.multiByteToWideCharWithSize(wideWindowName, windowName, strlen(windowName));
            this->windowHandle = CreateWindowEx(0, TEXT(S_FFWINCLASS_005A59C8), wideWindowName,
                WS_POPUP | WS_VISIBLE, 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), NULL, NULL,
                this->hInstance_0xa8, NULL);
#else
            // "FFwinClass"
            this->windowHandle = CreateWindowEx(0, s_FFwinClass_005a59c8, windowName, WS_POPUP | WS_VISIBLE, 0, 0,
                GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), NULL, NULL, this->hInstance_0xa8, NULL);
#endif
            return this->windowHandle != NULL;
        }

    }
}
}
