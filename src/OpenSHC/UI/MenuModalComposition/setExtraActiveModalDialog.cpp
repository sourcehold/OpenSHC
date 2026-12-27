#include "../MenuModalComposition.func.hpp"

#include "OpenSHC/Rendering/Bink/AIMessageQueue.func.hpp"
#include "OpenSHC/UI/Menu.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/UI/Enums/MenuItemHandleState.hpp"
#include "OpenSHC/UI/Enums/MenuModalBorderStyle.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {

    using OpenSHC::UI::Enums::MenuModalType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AA210
    // FUNCTION: STRONGHOLDCRUSADER 0x004AA0A0
    void MenuModalComposition::setExtraActiveModalDialog(MenuModalType menuModalID, int dialogX, int dialogY)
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
        this->activeModalDialogID = menuModalID;
        if (menuModalID != OpenSHC::UI::Enums::MMT_NONE) {
            memcpy(&this->modalMenu, this->findModalMenu(menuModalID), sizeof(MenuModal));
        }
        this->isDragging = 0;
        this->modalMenu.x = dialogX;
        this->modalMenu.y = dialogY;
        if ((this->modalMenu.borderStyle
                & (OpenSHC::UI::Enums::MMBS_TEXT_EDITOR_FRAME | OpenSHC::UI::Enums::MMBS_TILED_FRAME))
            != 0) {
            // tiled frames come in whole 24x24 tiles
            this->modalMenu.width = ((this->modalMenu.width - 1) / 24 + 1) * 24;
            this->modalMenu.height = ((this->modalMenu.height - 1) / 24 + 1) * 24;
        }
        // keep the dialog on screen
        if (dialogX < 0) {
            this->modalMenu.x = 0;
        }
        if (dialogY < 0) {
            this->modalMenu.y = 0;
        }
        if (this->modalMenu.x + this->modalMenu.width >= DAT_WindowAndDirectDraw.gameResolutionX) {
            this->modalMenu.x = DAT_WindowAndDirectDraw.gameResolutionX - this->modalMenu.width;
        }
        if (this->modalMenu.y + this->modalMenu.height >= DAT_WindowAndDirectDraw.gameResolutionY) {
            this->modalMenu.y = DAT_WindowAndDirectDraw.gameResolutionY - this->modalMenu.height;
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
