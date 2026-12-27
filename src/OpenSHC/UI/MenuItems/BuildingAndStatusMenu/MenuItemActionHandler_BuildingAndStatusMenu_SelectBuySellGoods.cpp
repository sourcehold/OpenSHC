#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00465BF0
        // FUNCTION: STRONGHOLDCRUSADER 0x004659E0
        void BuildingAndStatusMenu::MenuItemActionHandler_BuildingAndStatusMenu_SelectBuySellGoods(int resourceType)
        {
            if (DAT_GameState.isResourceTypeTradeable((Game::Resources::ResourceType)resourceType)) {
                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].marketSelectedResourceType
                    = resourceType;
                DAT_GameCore.buildingandstatusmenuMenuTabToSwitchTo = UI::Enums::BASMTT_MARKETPLACE_TRADE;
                DAT_GameCore.switchToMenuView(UI::Enums::MVT_BUILDING_AND_STATUS_MENU, 0);
            }
        }

    }
}
}
