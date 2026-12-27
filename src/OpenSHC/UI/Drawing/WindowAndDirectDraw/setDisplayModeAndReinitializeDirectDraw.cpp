#include "../WindowAndDirectDraw.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Rendering/Bink/BinkControlClass.func.hpp"
#include "OpenSHC/UI/Drawing/WindowAndDirectDraw.func.hpp"
#include "OpenSHC/Rendering/ScreenResolutionEnum.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BinkControlState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        using OpenSHC::Rendering::ScreenResolutionEnum;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00472BE0
        // FUNCTION: STRONGHOLDCRUSADER 0x004729B0
        void WindowAndDirectDraw::setDisplayModeAndReinitializeDirectDraw(
            BOOLEnum runAsExclusiveFullscreen, ScreenResolutionEnum resEnum)
        {
            if (this->drawingReady_0x0 != FALSE) {
                dword const pendingBltMode = this->pendingBltMode;
                this->pendingBltMode = 0;
                DAT_LowLevelMemory.fillMemory_ByteValue(
                    this->byteSizeofScreenResolution, 0, (void*)((int)(this->surfacePointer_screenMenu)));
                this->renderBltAndFlip(1);
                this->pendingBltMode = pendingBltMode;
            }
            this->releaseSurfacesAndDirectDraw(TRUE);
            this->runGameAsExclusiveFullscreen = runAsExclusiveFullscreen;
            this->currentGameResolution = resEnum;
            this->getDeviceCapsAndSetup();
            this->setupPreferredScreenResolution();
            this->setWindowStyleRectAndPosition();
            this->drawingReady_0x0 = this->initializeDirectDraw();
            // If DirectDraw can't start in the chosen resolution, retry once in 800x600, else ask to close.
            // a do-while behind the test, not a while loop: only this form gives the original's register choice
            if (this->drawingReady_0x0 == FALSE) {
                do {
                    if (this->currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                        this->postWindowCloseMessage = 1;
                        break;
                    }
                    this->currentGameResolution = OpenSHC::Rendering::SRE_800x600;
                    this->getDeviceCapsAndSetup();
                    this->setupPreferredScreenResolution();
                    this->setWindowStyleRectAndPosition();
                    this->drawingReady_0x0 = this->initializeDirectDraw();
                } while (this->drawingReady_0x0 == FALSE);
            }
            this->menuOverlayBltMode = 2;
            DAT_WindowAndDirectDraw.pendingMenuRedraw = 1;
            DAT_BinkControlState.stopBinkPlayback(0);
            DAT_BinkControlState.stopBinkPlayback(1);
        }

    }
}
}
