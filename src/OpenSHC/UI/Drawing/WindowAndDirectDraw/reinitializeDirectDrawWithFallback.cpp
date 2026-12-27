#include "../WindowAndDirectDraw.func.hpp"

#include "OpenSHC/Rendering/Bink/BinkControlClass.func.hpp"

#include "OpenSHC/Globals/DAT_BinkControlState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004701D0
        // FUNCTION: STRONGHOLDCRUSADER 0x0046FFB0
        void WindowAndDirectDraw::reinitializeDirectDrawWithFallback()
        {
            this->releaseSurfacesAndDirectDraw(TRUE);
            this->getDeviceCapsAndSetup();
            this->setupPreferredScreenResolution();
            this->setWindowStyleRectAndPosition();
            this->drawingReady_0x0 = this->initializeDirectDraw();
            // I think it tries again with the default resolution of 800x600 (assuming the DAT_CurrentResolution is
            // right). If it fails again, it sets another flag and also returns. -TheRedDaemon
            while (!this->drawingReady_0x0) {
                if (this->currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                    this->postWindowCloseMessage = 1;
                    break;
                }
                this->currentGameResolution = OpenSHC::Rendering::SRE_800x600;
                this->getDeviceCapsAndSetup();
                this->setupPreferredScreenResolution();
                this->setWindowStyleRectAndPosition();
                this->drawingReady_0x0 = this->initializeDirectDraw();
            }
            this->menuOverlayBltMode = 2;
            // The original writes this field through the global instance, not through this.
            DAT_WindowAndDirectDraw.pendingMenuRedraw = 1;
            DAT_BinkControlState.stopBinkPlayback(0);
            DAT_BinkControlState.stopBinkPlayback(1);
        }

    }
}
}
