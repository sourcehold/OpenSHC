#include "../WindowAndDirectDraw.func.hpp"

#include "OpenSHC/Rendering/ScreenResolutionEnum.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00467C20
        // FUNCTION: STRONGHOLDCRUSADER 0x004679F0
        WindowAndDirectDraw::WindowAndDirectDraw()
        {
            this->runGameAsExclusiveFullscreen = TRUE;
            this->currentGameResolution = OpenSHC::Rendering::SRE_neg1;
            this->drawingReady_0x0 = FALSE;
            this->windowMoveEventBlitCountdown = 0;
            this->gameFocused = FALSE;
            this->isNotProcessingInputEvents = FALSE;
            this->menuOverlayBltMode = 1;
            this->menuBarBltCount_0xcc = 0;
            this->not_DDCAPS2_CANBOBHARDWARE_0xe0 = FALSE;
            this->screenWidthOnInit_0x10 = GetSystemMetrics(SM_CXSCREEN);
            this->screenHeightOnInit_0x14 = GetSystemMetrics(SM_CYSCREEN);
            this->postWindowCloseMessage = 0;
            this->pointerToIDirectDrawInterface = NULL;
            this->directDrawBackbufferSurfacePointer = NULL;
            this->directDrawPrimarySurfacePointer = NULL;
            this->directDrawOffscreenSurfacePointer_screenMenu = NULL;
            this->directDrawOffscreenSurfacePointer_mapGame = NULL;
            this->surfacePointer_screenMenu = NULL;
            this->surfacePointer_mapGame = NULL;
            this->pendingMenuRedraw = FALSE;
            this->NOTSelfBufferOrWindowMode_0xf8 = TRUE;
        }

    }
}
}
