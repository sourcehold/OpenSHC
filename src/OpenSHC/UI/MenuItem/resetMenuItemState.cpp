#include "../MenuItem.func.hpp"

#include "OpenSHC/UI/Enums/MenuItemType.hpp"
#include "OpenSHC/UI/Enums/MenuItemTypeInt.hpp"

namespace OpenSHC {
namespace UI {

    using OpenSHC::UI::Enums::MenuItemType;
    using OpenSHC::UI::Enums::MenuItemTypeInt;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F4FC0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F4C30
    void MenuItem::resetMenuItemState()
    {
        this->hovering = 0;
        this->clicked = 0;
        this->secondItemTypeData.buttonState.repeatTime_OR_sliderMin_0x0 = 0;
        this->secondItemTypeData.buttonState.clickTimestamp_0x4 = 0;
        this->secondItemTypeData.buttonState.repeatCount_OR_sliderValue = 0;
        MenuItemTypeInt const itemType = this->menuItemType & Enums::MIT_MENU_ITEM_TYPE_ID_MASK;
        if (itemType == OpenSHC::UI::Enums::MIT_SLIDER || itemType == OpenSHC::UI::Enums::MIT_SCROLLBAR) {
            this->secondItemTypeData.buttonState.currentButtonPictureInGm_0xc = -1000;
        }
    }

}
}
