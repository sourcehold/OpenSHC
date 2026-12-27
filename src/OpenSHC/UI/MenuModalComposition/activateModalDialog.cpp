#include "../MenuModalComposition.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Rendering/Bink/AIMessageQueue.func.hpp"
#include "OpenSHC/UI/Menu.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/UI/Enums/MenuItemHandleState.hpp"
#include "OpenSHC/UI/Enums/MenuModalBorderStyle.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {

    using OpenSHC::UI::Enums::MenuModalType;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AA040
    // FUNCTION: STRONGHOLDCRUSADER 0x004A9ED0
    void MenuModalComposition::activateModalDialog(MenuModalType menuModalID, BOOLEnum retainOther)
    {
        if (!retainOther && this->slot == 0
            && DAT_MenuTextInputState.currentModalDialog != OpenSHC::UI::Enums::MMT_NO_MENU) {
            DAT_MenuTextInputState.clearAnyOtherModalDialogs();
        }
        if (this->activeModalDialogID == OpenSHC::UI::Enums::MMT_DISPLAY_AI_LORD_MESSAGE) {
            this->activeModalDialogID = OpenSHC::UI::Enums::MMT_NONE;
            if (DAT_VideoBikQueue.playNextStoredAIMessage()) {
                return;
            }
        }
        this->activeModalDialogID = menuModalID;
        if (menuModalID != OpenSHC::UI::Enums::MMT_NONE) {
            memcpy(&this->modalMenu, this->findModalMenu(menuModalID), sizeof(MenuModal));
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
        Menu* const menu = this->modalMenu.pointerToMenu;
        if (menu != NULL) {
            menu->handleMenuItems(OpenSHC::UI::Enums::MIHS_RESET_MENU_ITEM_STATE);
            menu->tooltipState = 0;
            // pointerToMenu is read again for these two stores, as the original does
            this->modalMenu.pointerToMenu->clickHighlightDuration = 0;
            this->modalMenu.pointerToMenu->one = 1;
        }
    }

}
}
