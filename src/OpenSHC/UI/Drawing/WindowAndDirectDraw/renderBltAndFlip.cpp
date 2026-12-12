#include "../WindowAndDirectDraw.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_UIDragDropDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADER 0x00470040
        void WindowAndDirectDraw::renderBltAndFlip(int request)
        {
            RECT destinationRect;
            RECT sourceRect;
            int menuBarHeight = 128;
            BOOL mapBltPending = FALSE;
            // request is 1 when the picture has to go out now (WM_PAINT, the load/save bar, after clearing the
            // surface), else 0; no caller in this build passes 100 or more
            if (request >= 100) {
                request -= 100;
            }
            if (this->pendingBltMode != 0) {
                mapBltPending = TRUE;
            }
            if (request != 0) {
                this->windowMoveEventBlitCountdown = 0;
            }
            if (!this->drawingReady_0x0) {
                DAT_UIDragDropDefinedData::instance.MenuView_TriggerInitial = TRUE;
                return;
            }
            if (GetForegroundWindow() != this->windowHandle) {
                DAT_UIDragDropDefinedData::instance.MenuView_TriggerInitial = TRUE;
                return;
            }
            if (this->windowMoveEventBlitCountdown != 0) {
                DAT_UIDragDropDefinedData::instance.MenuView_TriggerInitial = TRUE;
                this->windowMoveEventBlitCountdown--;
                return;
            }
            DWORD const now = timeGetTime();
            // The time since the last blit is taken before the mode test, and mode 1 overrides it instead of
            // skipping the test (written as `else if (now - last < 5)` the subtraction sinks into the else arm, which
            // the original does not do).
            int elapsed = now - this->windowRenderTimeUnk_0x1e0;
            // unk_resetViewportRelated 1 is set when modal dialogs close, 2 by the build, status and editor menus
            // (also the menu bar); no writer stores 3 or 4 as a constant
            if (this->unk_resetViewportRelated == 1) {
                mapBltPending = FALSE;
                this->pendingBltMode = 0;
                elapsed = 5;
            }
            // This may be an actual max fps: 200fps. But only other certain conditions? -TheRedDaemon
            if (elapsed < 5) {
                return;
            }
            this->windowRenderTimeUnk_0x1e0 = now;
            if (!mapBltPending) {
                sourceRect.left = 0;
                sourceRect.top = 0;
                sourceRect.right = this->gameResolutionX;
                sourceRect.bottom = this->gameResolutionY;
                if (request == 1) {
                    // a debug text with the two surface pointers, built and never shown (the original keeps the call)
                    char debugText[2000];
                    MACRO_CALL(OpenSHC::OS_Func::_sprintf)(debugText, s_Vid__d__sys__d_005a6208,
                        this->directDrawBackbufferSurfacePointer, this->directDrawOffscreenSurfacePointer_screenMenu);
                }
                if (this->runGameAsExclusiveFullscreen) {
                    this->directDrawBackbufferSurfacePointer->BltFast(0, 0,
                        this->directDrawOffscreenSurfacePointer_screenMenu, &this->clientOnScreenCoords,
                        DDBLTFAST_WAIT);
                } else {
                    destinationRect = this->clientOnScreenCoords;
                    MACRO_CALL_MEMBER(
                        OpenSHC::UI::Drawing::WindowAndDirectDraw_Func::adjustForNotExclusiveFullscreenUnk, this)(
                        &destinationRect, &sourceRect);
                    this->directDrawBackbufferSurfacePointer->Blt(&destinationRect,
                        this->directDrawOffscreenSurfacePointer_screenMenu, &sourceRect, DDBLT_WAIT, NULL);
                }
            }
            // pendingBltMode (set by RenderLoadAndSaveBar and WinMain): 1 the map above the 128-pixel menu bar, 2 the
            // map over the whole height
            if (this->pendingBltMode != 0) {
                // both camera offsets are read in front of the mode test, as in the original
                int const cameraOffsetX = DAT_ViewportRenderState::instance.viewportState.currentCameraOffsetX;
                int const cameraOffsetY = DAT_ViewportRenderState::instance.viewportState.currentCameraOffsetY;
                if (this->pendingBltMode == 2) {
                    menuBarHeight = 0;
                }
                sourceRect.left = cameraOffsetX;
                sourceRect.right = cameraOffsetX + DAT_WindowAndDirectDraw::instance.resolutionX;
                sourceRect.top = cameraOffsetY;
                sourceRect.bottom = DAT_WindowAndDirectDraw::instance.resolutionY - menuBarHeight + cameraOffsetY;
                destinationRect.left = this->clientOnScreenCoords.left;
                destinationRect.top = this->clientOnScreenCoords.top;
                destinationRect.right = this->clientOnScreenCoords.left + DAT_WindowAndDirectDraw::instance.resolutionX;
                destinationRect.bottom
                    = this->clientOnScreenCoords.top - menuBarHeight + DAT_WindowAndDirectDraw::instance.resolutionY;
                MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::WindowAndDirectDraw_Func::adjustForNotExclusiveFullscreenUnk,
                    this)(&destinationRect, &sourceRect);
                this->directDrawBackbufferSurfacePointer->Blt(
                    &destinationRect, this->directDrawOffscreenSurfacePointer_mapGame, &sourceRect, DDBLT_WAIT, NULL);
                // the menu bar (mode 2) or one of the two menu panels (modes 3 and 4) from the screen menu surface
                // over the map; the original has this block twice, word for word: here and after the flip
                if (this->unk_resetViewportRelated == 2 && DAT_WindowAndDirectDraw::instance.pendingBltMode != 2) {
                    this->mbr_0xcc++;
                    int const resolutionY = DAT_WindowAndDirectDraw::instance.resolutionY;
                    int const resolutionX = DAT_WindowAndDirectDraw::instance.resolutionX;
                    sourceRect.top = resolutionY - 128;
                    sourceRect.bottom = resolutionY;
                    destinationRect.left = this->clientOnScreenCoords.left;
                    destinationRect.right = this->clientOnScreenCoords.left + resolutionX;
                    destinationRect.bottom = resolutionY + this->clientOnScreenCoords.top;
                    sourceRect.right = resolutionX;
                    destinationRect.top = destinationRect.bottom - 128;
                    sourceRect.left = 0;
                    MACRO_CALL_MEMBER(
                        OpenSHC::UI::Drawing::WindowAndDirectDraw_Func::adjustForNotExclusiveFullscreenUnk, this)(
                        &destinationRect, &sourceRect);
                    this->directDrawBackbufferSurfacePointer->Blt(&destinationRect,
                        this->directDrawOffscreenSurfacePointer_screenMenu, &sourceRect, DDBLT_WAIT, NULL);
                } else if (this->unk_resetViewportRelated == 3) {
                    sourceRect.left = DAT_MenuHandlerState::instance.x + 571;
                    sourceRect.top = DAT_MenuHandlerState::instance.y + 465;
                    sourceRect.right = DAT_MenuHandlerState::instance.x + 697;
                    sourceRect.bottom = DAT_MenuHandlerState::instance.y + 591;
                    destinationRect.left = DAT_MenuHandlerState::instance.x + this->clientOnScreenCoords.left + 571;
                    destinationRect.top = DAT_MenuHandlerState::instance.y + this->clientOnScreenCoords.top + 465;
                    destinationRect.right = DAT_MenuHandlerState::instance.x + this->clientOnScreenCoords.left + 697;
                    destinationRect.bottom = DAT_MenuHandlerState::instance.y + this->clientOnScreenCoords.top + 591;
                    MACRO_CALL_MEMBER(
                        OpenSHC::UI::Drawing::WindowAndDirectDraw_Func::adjustForNotExclusiveFullscreenUnk, this)(
                        &destinationRect, &sourceRect);
                    this->directDrawBackbufferSurfacePointer->Blt(&destinationRect,
                        this->directDrawOffscreenSurfacePointer_screenMenu, &sourceRect, DDBLT_WAIT, NULL);
                } else if (this->unk_resetViewportRelated == 4) {
                    sourceRect.left = DAT_MenuHandlerState::instance.x + 664;
                    sourceRect.top = DAT_MenuHandlerState::instance.y + 464;
                    sourceRect.right = DAT_MenuHandlerState::instance.x + 792;
                    sourceRect.bottom = DAT_MenuHandlerState::instance.y + 592;
                    destinationRect.left = DAT_MenuHandlerState::instance.x + this->clientOnScreenCoords.left + 664;
                    destinationRect.top = DAT_MenuHandlerState::instance.y + this->clientOnScreenCoords.top + 464;
                    destinationRect.right = DAT_MenuHandlerState::instance.x + this->clientOnScreenCoords.left + 792;
                    destinationRect.bottom = DAT_MenuHandlerState::instance.y + this->clientOnScreenCoords.top + 592;
                    MACRO_CALL_MEMBER(
                        OpenSHC::UI::Drawing::WindowAndDirectDraw_Func::adjustForNotExclusiveFullscreenUnk, this)(
                        &destinationRect, &sourceRect);
                    this->directDrawBackbufferSurfacePointer->Blt(&destinationRect,
                        this->directDrawOffscreenSurfacePointer_screenMenu, &sourceRect, DDBLT_WAIT, NULL);
                }
            }
            if (this->NOTSelfBufferOrWindowMode_0xf8 == TRUE) {
                this->directDrawPrimarySurfacePointer->Flip(NULL, DDFLIP_WAIT);
                // the menu bar or panel again, as after the map blit
                if (this->unk_resetViewportRelated == 2 && DAT_WindowAndDirectDraw::instance.pendingBltMode != 2) {
                    this->mbr_0xcc++;
                    int const resolutionY = DAT_WindowAndDirectDraw::instance.resolutionY;
                    int const resolutionX = DAT_WindowAndDirectDraw::instance.resolutionX;
                    sourceRect.top = resolutionY - 128;
                    sourceRect.bottom = resolutionY;
                    destinationRect.left = this->clientOnScreenCoords.left;
                    destinationRect.right = this->clientOnScreenCoords.left + resolutionX;
                    destinationRect.bottom = resolutionY + this->clientOnScreenCoords.top;
                    sourceRect.right = resolutionX;
                    destinationRect.top = destinationRect.bottom - 128;
                    sourceRect.left = 0;
                    MACRO_CALL_MEMBER(
                        OpenSHC::UI::Drawing::WindowAndDirectDraw_Func::adjustForNotExclusiveFullscreenUnk, this)(
                        &destinationRect, &sourceRect);
                    this->directDrawBackbufferSurfacePointer->Blt(&destinationRect,
                        this->directDrawOffscreenSurfacePointer_screenMenu, &sourceRect, DDBLT_WAIT, NULL);
                } else if (this->unk_resetViewportRelated == 3) {
                    sourceRect.left = DAT_MenuHandlerState::instance.x + 571;
                    sourceRect.top = DAT_MenuHandlerState::instance.y + 465;
                    sourceRect.right = DAT_MenuHandlerState::instance.x + 697;
                    sourceRect.bottom = DAT_MenuHandlerState::instance.y + 591;
                    destinationRect.left = DAT_MenuHandlerState::instance.x + this->clientOnScreenCoords.left + 571;
                    destinationRect.top = DAT_MenuHandlerState::instance.y + this->clientOnScreenCoords.top + 465;
                    destinationRect.right = DAT_MenuHandlerState::instance.x + this->clientOnScreenCoords.left + 697;
                    destinationRect.bottom = DAT_MenuHandlerState::instance.y + this->clientOnScreenCoords.top + 591;
                    MACRO_CALL_MEMBER(
                        OpenSHC::UI::Drawing::WindowAndDirectDraw_Func::adjustForNotExclusiveFullscreenUnk, this)(
                        &destinationRect, &sourceRect);
                    this->directDrawBackbufferSurfacePointer->Blt(&destinationRect,
                        this->directDrawOffscreenSurfacePointer_screenMenu, &sourceRect, DDBLT_WAIT, NULL);
                } else if (this->unk_resetViewportRelated == 4) {
                    sourceRect.left = DAT_MenuHandlerState::instance.x + 664;
                    sourceRect.top = DAT_MenuHandlerState::instance.y + 464;
                    sourceRect.right = DAT_MenuHandlerState::instance.x + 792;
                    sourceRect.bottom = DAT_MenuHandlerState::instance.y + 592;
                    destinationRect.left = DAT_MenuHandlerState::instance.x + this->clientOnScreenCoords.left + 664;
                    destinationRect.top = DAT_MenuHandlerState::instance.y + this->clientOnScreenCoords.top + 464;
                    destinationRect.right = DAT_MenuHandlerState::instance.x + this->clientOnScreenCoords.left + 792;
                    destinationRect.bottom = DAT_MenuHandlerState::instance.y + this->clientOnScreenCoords.top + 592;
                    MACRO_CALL_MEMBER(
                        OpenSHC::UI::Drawing::WindowAndDirectDraw_Func::adjustForNotExclusiveFullscreenUnk, this)(
                        &destinationRect, &sourceRect);
                    this->directDrawBackbufferSurfacePointer->Blt(&destinationRect,
                        this->directDrawOffscreenSurfacePointer_screenMenu, &sourceRect, DDBLT_WAIT, NULL);
                }
            }
            DAT_WindowAndDirectDraw::instance.pendingBltMode = 0;
            this->unk_resetViewportRelated = 0;
        }

    }
}
}
