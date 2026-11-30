#include "../WindowAndDirectDraw.func.hpp"

namespace OpenSHC {
namespace UI {
    namespace Rendering {

        // FUNCTION: STRONGHOLDCRUSADER 0x004707F0
        void WindowAndDirectDraw::bltScreenMenuSurfaceToScreen(
            int windowedX, int windowedY, int windowedWidth, int windowedHeigth)
        {
            if (!this->drawingReady_0x0) {
                return;
            }
            HWND__* const _windowHandle = GetForegroundWindow();
            if (_windowHandle != this->windowHandle) {
                return;
            }
            tagRECT _sourceRect;
            tagRECT _destinationRect;
            if (!this->NOTSelfBufferOrWindowMode_0xf8) {
                _sourceRect.left = windowedX - 32;
                _sourceRect.top = windowedY - 8;
                _sourceRect.right = windowedWidth + 32;
                _sourceRect.bottom = windowedHeigth + 8;
                _destinationRect.left = this->clientOnScreenCoords.left - 32 + windowedX;
                _destinationRect.top = this->clientOnScreenCoords.top - 8 + windowedY;
                _destinationRect.right = this->clientOnScreenCoords.left + 32 + windowedWidth;
                _destinationRect.bottom = this->clientOnScreenCoords.top + 8 + windowedHeigth;
            } else {
                _sourceRect.left = 0;
                _sourceRect.top = 0;
                _sourceRect.right = this->gameResolutionX;
                _sourceRect.bottom = this->gameResolutionY;
                _destinationRect.left = 0;
                _destinationRect.top = 0;
                _destinationRect.right = this->gameResolutionX;
                _destinationRect.bottom = this->gameResolutionY;
            }
            MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::WindowAndDirectDraw_Func::adjustForNotExclusiveFullscreenUnk,
                this)(&_destinationRect, &_sourceRect);
            this->directDrawBackbufferSurfacePointer->Blt(
                &_destinationRect, this->directDrawOffscreenSurfacePointer_screenMenu, &_sourceRect, DDBLT_WAIT, NULL);
            if (this->NOTSelfBufferOrWindowMode_0xf8 == TRUE) {
                this->directDrawPrimarySurfacePointer->Flip(NULL, DDFLIP_WAIT);
            }
        }

    }
}
}
