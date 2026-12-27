#include "../Menu.func.hpp"

#include "OpenSHC/UI/UCPointerStruct.func.hpp"

#include "OpenSHC/Globals/DAT_MenuHandlerState.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F6D60
    // FUNCTION: STRONGHOLDCRUSADER 0x004F69D0
    void Menu::loadMenuElements(int ucPositionIndex)
    {
        for (MenuItem* item = this->menuItemArray; item->menuItemType != 102; ++item) {
            if (item->ucID >= 0) {
                DAT_MenuHandlerState.ucPtrStruct.loadMenuElement(item->ucID, &item->position.position.x,
                    &item->position.position.y, &item->isDeactivated_0x36, ucPositionIndex);
            }
        }
    }

}
}
