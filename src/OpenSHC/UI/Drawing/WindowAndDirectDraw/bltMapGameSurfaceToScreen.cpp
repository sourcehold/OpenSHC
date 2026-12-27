#include "../WindowAndDirectDraw.func.hpp"

#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00470900
        // FUNCTION: STRONGHOLDCRUSADER 0x004706E0
        void WindowAndDirectDraw::bltMapGameSurfaceToScreen(
            int windowedX, int windowedY, int windowedWidth, int windowedHeigth)
        {
            if (!this->drawingReady_0x0) {
                return;
            }
            if (GetForegroundWindow() != this->windowHandle) {
                return;
            }
            RECT sourceRect;
            RECT destinationRect;
            int const cameraOffsetX = DAT_ViewportRenderState.viewportState.currentCameraOffsetX;
            // both offsets read up front: with the y offset read in place, the two arms' right and bottom stores
            // end up in other registers and are not merged into one tail as in the original
            int const cameraOffsetY = DAT_ViewportRenderState.viewportState.currentCameraOffsetY;
            if (!this->NOTSelfBufferOrWindowMode_0xf8) {
                sourceRect.left = windowedX - 32;
                sourceRect.top = windowedY - 8;
                sourceRect.right = windowedWidth + 32;
                sourceRect.bottom = windowedHeigth + 8;
                destinationRect.left = this->clientOnScreenCoords.left - cameraOffsetX + windowedX - 32;
                destinationRect.top = this->clientOnScreenCoords.top - cameraOffsetY + windowedY - 8;
                destinationRect.right = this->clientOnScreenCoords.left - cameraOffsetX + windowedWidth + 32;
                destinationRect.bottom = this->clientOnScreenCoords.top - cameraOffsetY + windowedHeigth + 8;
            } else {
                sourceRect.left = 0;
                sourceRect.top = 0;
                sourceRect.right = this->gameResolutionX;
                sourceRect.bottom = this->gameResolutionY;
                destinationRect.left = 0;
                destinationRect.top = 0;
                destinationRect.right = this->gameResolutionX;
                destinationRect.bottom = this->gameResolutionY;
            }
            this->clipBltRectsToScreenInWindowedMode(&destinationRect, &sourceRect);
            this->directDrawBackbufferSurfacePointer->Blt(
                &destinationRect, this->directDrawOffscreenSurfacePointer_mapGame, &sourceRect, DDBLT_WAIT, NULL);
            // compared with TRUE, though the same field is tested for truth above: the original compares with 1 here
            // and with 0 there (a truth test here loses the match)
            if (this->NOTSelfBufferOrWindowMode_0xf8 == TRUE) {
                this->directDrawPrimarySurfacePointer->Flip(NULL, DDFLIP_WAIT);
            }
        }

    }
}
}
