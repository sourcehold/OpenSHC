#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00465250
        // FUNCTION: STRONGHOLDCRUSADER 0x00465040
        BOOLEnum BuildingAndStatusMenu::HasEnoughGold(int unitType)
        {
            int goldCost = 0;
            if (unitType == Map::Units::UT_E_ENGINEER) {
                goldCost = 30;
            } else if (unitType == Map::Units::UT_E_LADDER) {
                goldCost = 4;
            } else if (unitType == Map::Units::UT_E_MONK) {
                goldCost = 10;
            }
            return DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                       .currentResources[Game::Resources::RT_GOLD]
                >= goldCost;
        }

    }
}
}
