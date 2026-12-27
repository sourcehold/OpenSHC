#include "../MenuModalComposition.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Rendering/Bink/AIMessageQueue.func.hpp"
#include "OpenSHC/UI/Drawing/WindowAndDirectDraw.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/UI/Enums/MenuModalBorderStyle.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/DWORD_00df5534.hpp"

namespace OpenSHC {
namespace UI {

    using OpenSHC::UI::Enums::MenuModalType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B2990
    // FUNCTION: STRONGHOLDCRUSADER 0x004B2820
    void MenuModalComposition::renderModalDialogOnceToScreen(MenuModalType modalDialogID)
    {
        if (this->slot == 0 && DAT_MenuTextInputState.currentModalDialog != OpenSHC::UI::Enums::MMT_NO_MENU) {
            DAT_MenuTextInputState.clearAnyOtherModalDialogs();
        }
        if (this->activeModalDialogID == OpenSHC::UI::Enums::MMT_DISPLAY_AI_LORD_MESSAGE) {
            this->activeModalDialogID = OpenSHC::UI::Enums::MMT_NONE;
            if (DAT_VideoBikQueue.playNextStoredAIMessage()) {
                return;
            }
        }
        this->activeModalDialogID = modalDialogID;
        if (modalDialogID != OpenSHC::UI::Enums::MMT_NONE) {
            memcpy(&this->modalMenu, this->findModalMenu(modalDialogID), sizeof(MenuModal));
        }
        this->isDragging = 0;
        if ((this->modalMenu.borderStyle
                & (OpenSHC::UI::Enums::MMBS_TEXT_EDITOR_FRAME | OpenSHC::UI::Enums::MMBS_TILED_FRAME))
            != 0) {
            // tiled frames come in whole 24x24 tiles
            this->modalMenu.width = ((this->modalMenu.width - 1) / 24 + 1) * 24;
            this->modalMenu.height = ((this->modalMenu.height - 1) / 24 + 1) * 24;
        }
        if (DAT_GameCore.getAreWeInAInGameMenu()) {
            if (this->modalMenu.x == -1) {
                this->modalMenu.x = DAT_WindowAndDirectDraw.gameResolutionX / 2 - this->modalMenu.width / 2;
            } else {
                this->modalMenu.x += (DAT_WindowAndDirectDraw.gameResolutionX - 800) / 2;
            }
            if (this->modalMenu.y == -1) {
                // centred over the map, above the 128 pixel high menu bar
                this->modalMenu.y = (DAT_WindowAndDirectDraw.gameResolutionY - 128) / 2 - this->modalMenu.height / 2;
            } else {
                this->modalMenu.y += (DAT_WindowAndDirectDraw.gameResolutionY - 600) / 2;
            }
        } else {
            if (this->modalMenu.x == -1) {
                this->modalMenu.x = DAT_WindowAndDirectDraw.gameResolutionX / 2 - this->modalMenu.width / 2;
            } else {
                this->modalMenu.x += (DAT_WindowAndDirectDraw.gameResolutionX - 800) / 2;
            }
            if (this->modalMenu.y == -1) {
                this->modalMenu.y = DAT_WindowAndDirectDraw.gameResolutionY / 2 - this->modalMenu.height / 2;
            } else {
                this->modalMenu.y += (DAT_WindowAndDirectDraw.gameResolutionY - 600) / 2;
            }
        }
        this->disappearAfter = 32;
        this->mbr_0x6c = 0;
        this->timeItIsSet = timeGetTime();
        if ((this->modalMenu.borderStyle & OpenSHC::UI::Enums::MMBS_FADES_OUT) != 0) {
            this->disappearAfter = 0;
        }
        this->renderMenuModal();
        if (30 < (int)(this->timeItIsSet - DWORD_00df5534)) {
            DWORD_00df5534 = this->timeItIsSet;
            // show the dialog right away: blit its rectangle to the screen. The call is tested directly and
            // each arm has its own x and y (with locals in front of the test, the match is lost)
            if (DAT_GameCore.getAreWeInAInGameMenu()) {
                int const x = this->modalMenu.x + DAT_ViewportRenderState.viewportState.currentCameraOffsetX;
                int const y = this->modalMenu.y + DAT_ViewportRenderState.viewportState.currentCameraOffsetY;
                DAT_PencilRenderCore.surfaceTarget = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                DAT_WindowAndDirectDraw.bltMapGameSurfaceToScreen(
                    x, y, this->modalMenu.width + x, this->modalMenu.height + y);
            } else {
                int const x = this->modalMenu.x;
                int const y = this->modalMenu.y;
                DAT_WindowAndDirectDraw.bltScreenMenuSurfaceToScreen(
                    x, y, this->modalMenu.width + x, this->modalMenu.height + y);
            }
        }
        this->activeModalDialogID = OpenSHC::UI::Enums::MMT_NONE;
    }

}
}
