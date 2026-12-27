#include "../WindowAndDirectDraw.func.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00470170
        // FUNCTION: STRONGHOLDCRUSADER 0x0046FF50
        void WindowAndDirectDraw::createCrusaderWindow(HINSTANCE hInstance, LPCSTR windowName, uint cursorResource)
        {
            this->hInstance_0xa8 = hInstance;
            if (!this->createWindow(windowName, cursorResource)) {
                return;
            }
            CoInitialize(NULL);
            this->getDeviceCapsAndSetup();
            if (this->currentGameResolution >= 0) {
                this->setupPreferredScreenResolution();
            }
            this->setWindowStyleRectAndPosition();
            this->lastBltTime_0x1e0 = timeGetTime();
        }

    }
}
}
