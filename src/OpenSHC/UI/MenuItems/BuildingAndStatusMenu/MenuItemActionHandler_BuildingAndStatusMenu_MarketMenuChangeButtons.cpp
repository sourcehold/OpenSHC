#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace BuildingAndStatusMenu {

            using OpenSHC::UI::Enums::MenuViewType;

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00465B30
            // FUNCTION: STRONGHOLDCRUSADER 0x00465920
            void MenuItemActionHandler_BuildingAndStatusMenu_MarketMenuChangeButtons(int tabType)
            {
                DAT_GameCore.buildingandstatusmenuMenuTabToSwitchTo = tabType;
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_BUILDING_AND_STATUS_MENU, 0);
                DAT_GameCore.lastMarketMenuTabType = tabType;
            }

        }
    }
}
}
