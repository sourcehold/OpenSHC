#include "../BuildingAndStatusMenu.func.hpp"

#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TroopDefinedData.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        using OpenSHC::Map::Units::EuroRecruitableState;
        using OpenSHC::Map::Units::UnitType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00465090
        // FUNCTION: STRONGHOLDCRUSADER 0x00464E80
        EuroRecruitableState BuildingAndStatusMenu::GetUnitRecruitPermission(UnitType unitType)
        {
            if (!DAT_GameState.mapAndTime.mercRecruitable[unitType - Map::Units::UT_A_ARCHER]) {
                return Map::Units::ERS_NOT_ALLOWED_TO_RECRUIT;
            }
            int const player = DAT_GameSynchronyState.currentPlayerSlotID;
            if (DAT_GameState.playerDataArray[player].armySize
                    + DAT_GameState.playerDataArray[player].pendingRecruitCount
                >= DAT_GameState.mapAndTime.armySizeLimit) {
                return Map::Units::ERS_UNABLE_BECAUSE_MAX_ARMY;
            }
            if (DAT_GameState.playerDataArray[player].currentResources[Game::Resources::RT_GOLD]
                < DAT_TroopDefinedData.NonEuroUnitCost[unitType - Map::Units::UT_A_ARCHER]) {
                return Map::Units::ERS_CAN_NOT_RECRUIT;
            }
            if (DAT_GameState.playerDataArray[player].availablePeasantsOrHousedPeasants
                    - DAT_GameState.playerDataArray[player].unrecruitablePeasantCount
                <= 0) {
                return Map::Units::ERS_UNABLE_MISSING_PEASANTS;
            }
            return Map::Units::ERS_CAN_RECRUIT;
        }

    }
}
}
