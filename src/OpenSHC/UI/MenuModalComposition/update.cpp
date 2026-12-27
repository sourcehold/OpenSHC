#include "../MenuModalComposition.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/UI/Menu.func.hpp"
#include "OpenSHC/UI/Enums/MenuModalBorderStyle.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AA360
    // FUNCTION: STRONGHOLDCRUSADER 0x004AA1F0
    void MenuModalComposition::update()
    {
        this->capturesInput = 0;
        this->isMouseOverPassThroughModal = 0;
        if (this->activeModalDialogID == OpenSHC::UI::Enums::MMT_NONE) {
            return;
        }
        if ((this->modalMenu.borderStyle & OpenSHC::UI::Enums::MMBS_DRAGGABLE) != 0
            && (this->modalMenu.borderStyle & OpenSHC::UI::Enums::MMBS_TITLE_BAR) != 0) {
            // the dialog can be dragged by its 12 pixel title bar
            if (DAT_MouseState.leftClickStart != 0 && this->isDragging == 0
                && DAT_MouseState.screenSpaceX >= this->modalMenu.x
                && DAT_MouseState.screenSpaceX < this->modalMenu.x + this->modalMenu.width
                && DAT_MouseState.screenSpaceY >= this->modalMenu.y
                && DAT_MouseState.screenSpaceY < this->modalMenu.y + 12) {
                this->isDragging = 1;
                this->mouseRelativeX = DAT_MouseState.screenSpaceX - this->modalMenu.x;
                this->mouseRelativeY = DAT_MouseState.screenSpaceY - this->modalMenu.y;
            } else if (this->isDragging != 0) {
                if (!DAT_MouseState.leftClickState) {
                    this->isDragging = 0;
                } else {
                    this->modalMenu.x = DAT_MouseState.screenSpaceX - this->mouseRelativeX;
                    this->modalMenu.y = DAT_MouseState.screenSpaceY - this->mouseRelativeY;
                    if (this->modalMenu.x < 0) {
                        this->modalMenu.x = 0;
                    }
                    if (this->modalMenu.y < 0) {
                        this->modalMenu.y = 0;
                    }
                    if (DAT_GameCore.getAreWeInAInGameMenu()) {
                        if (this->modalMenu.x + this->modalMenu.width >= DAT_WindowAndDirectDraw.gameResolutionX) {
                            this->modalMenu.x = DAT_WindowAndDirectDraw.gameResolutionX - this->modalMenu.width;
                        }
                        // stay above the 128 pixel high menu bar
                        if (this->modalMenu.y + this->modalMenu.height
                            >= DAT_WindowAndDirectDraw.gameResolutionY - 128) {
                            this->modalMenu.y = DAT_WindowAndDirectDraw.gameResolutionY - this->modalMenu.height - 128;
                        }
                    } else {
                        if (this->modalMenu.x + this->modalMenu.width >= DAT_WindowAndDirectDraw.gameResolutionX) {
                            this->modalMenu.x = DAT_WindowAndDirectDraw.gameResolutionX - this->modalMenu.width;
                        }
                        if (this->modalMenu.y + this->modalMenu.height >= DAT_WindowAndDirectDraw.gameResolutionY) {
                            this->modalMenu.y = DAT_WindowAndDirectDraw.gameResolutionY - this->modalMenu.height;
                        }
                    }
                }
            }
        }
        Menu* const menu = this->modalMenu.pointerToMenu;
        if (menu != NULL) {
            // y is read first and pointerToMenu again for the call, as the original does
            int const y = this->modalMenu.y;
            menu->xPosition = this->modalMenu.x;
            menu->yPosition = y;
            this->modalMenu.pointerToMenu->updateMenuButtons();
        }
        if (this->capturesInput != -1) {
            if ((DAT_MouseState.screenSpaceX >= this->modalMenu.x
                    && DAT_MouseState.screenSpaceX < this->modalMenu.x + this->modalMenu.width
                    && DAT_MouseState.screenSpaceY >= this->modalMenu.y
                    && DAT_MouseState.screenSpaceY < this->modalMenu.y + this->modalMenu.height)
                || this->isDragging != 0) {
                this->capturesInput = 1;
            }
            if (!DAT_GameCore.getAreWeInAInGameMenu()
                && DAT_GameCore.currentMenuViewType != OpenSHC::UI::Enums::MVT_SCENARIO_DESCRIPTION) {
                this->capturesInput = 1;
            }
            if (this->slot == 0 && DAT_GameCore.isGameHaltingMenuOpen()) {
                this->capturesInput = 1;
            }
        } else {
            this->capturesInput = 0;
        }
        if ((this->modalMenu.borderStyle & OpenSHC::UI::Enums::MMBS_CAPTURE_INPUT_ONLY_OVER_ITEMS) != 0) {
            this->capturesInput = DAT_MenuHandlerState.isMouseOverMenuItem_0x3c != 0;
        }
        if ((this->modalMenu.borderStyle & OpenSHC::UI::Enums::MMBS_PASS_THROUGH_INPUT) != 0) {
            if (this->capturesInput != 0
                && this->activeModalDialogID != OpenSHC::UI::Enums::MMT_DISPLAY_SCENARIO_HELP_TEXT) {
                this->isMouseOverPassThroughModal = 1;
            }
            this->capturesInput = 0;
        }
    }

}
}
