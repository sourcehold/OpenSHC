#include "../BuildingAndStatusPanel.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/UI/Tutorial.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/INT_00b96120.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using Map::Buildings::BuildingType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043E6D0
        // FUNCTION: STRONGHOLDCRUSADER 0x0043E490
        void BuildingAndStatusPanel::MenuItemActionHandler_BuildingAndStatusMenu_StatusMenuButtons(int tabType)
        {
            if (tabType == UI::Enums::BASMTT_STATUS_OVERVIEW
                && DAT_GameCore.buildingandstatusmenuMenuTabToSwitchTo == UI::Enums::BASMTT_STATUS_FOOD
                && INT_00b96120 == UI::Enums::BASMTT_GRANARY_OR_MPMENU_TCPIP) {
                tabType = UI::Enums::BASMTT_GRANARY_OR_MPMENU_TCPIP;
            }
            DAT_GameCore.buildingandstatusmenuMenuTabToSwitchTo = tabType;
            DAT_GameCore.switchToMenuView(UI::Enums::MVT_BUILDING_AND_STATUS_MENU, 0);
            if (DAT_GameCore.gameMode_2 == Game::GM_CRUSADER_TUTORIAL && tabType != UI::Enums::BASMTT_STATUS_OVERVIEW) {
                OpenSHC::UI::Tutorial::SetTutorialBuildingActionState(15, (BuildingType)tabType);
            }
        }

    }
}
}
