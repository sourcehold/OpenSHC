#include "../Menu.func.hpp"

#include "OpenSHC/UI/Enums/MenuItemHandleState.hpp"
#include "OpenSHC/UI/MenuItem.hpp"

#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"

namespace OpenSHC {
namespace UI {

    using OpenSHC::UI::MenuItem;
    using OpenSHC::UI::Enums::MenuItemHandleState;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F6800
    // FUNCTION: STRONGHOLDCRUSADER 0x004F6470
    void Menu::updateMenuButtons()
    {
        if (this->hoveredItem == NULL) {
            this->lastHoveredItem_0x3c = NULL;
        }
        this->hoveredItem = NULL;
        this->hoverSoundPlayed = 0;
        DAT_MenuHandlerState.isMouseOverMenuItem_0x3c = 0;
        this->handleMenuItems(OpenSHC::UI::Enums::MIHS_HANDLE_INPUT_CALLBACKS);
        this->one = 0;
    }

}
}
