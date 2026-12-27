#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051FDF0
        // FUNCTION: STRONGHOLDCRUSADER 0x0051FA70
        void TroopValueState::recomputeTotalTroopValueOfTroopsNearKeep()
        {
            for (int player = 0; player < countof(DAT_TroopValueState.attackInfo.playerTotalTroopValueOfTroopsNearKeep);
                ++player) {
                DAT_TroopValueState.attackInfo.playerTotalTroopValueOfTroopsNearKeep[player] = 0;
            }
            for (int unitID = 1; unitID < DAT_UnitsState.maxUnitCount; ++unitID) {
                Unit* const unit = &DAT_UnitsState.units[unitID];
                if (unit->logicalState == Map::Units::ULS_INVISIBLE || unit->dying
                    || !unit->isSelectable_OR_matchTime) {
                    continue;
                }
                UnitTypeShort const troopType = unit->unitType;
                if (troopType == Map::Units::UT_E_ENGINEER || troopType == Map::Units::UT_TUNNELER
                    || troopType == Map::Units::UT_E_LADDER) {
                    continue;
                }
                int const playerID = unit->owner;
                DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                    DAT_GameState.playerDataArray[playerID]
                        .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                        .xEntry,
                    DAT_GameState.playerDataArray[playerID]
                        .buildingEntryInfos[Game::Player::Enums::BEIE_CAMPGROUND]
                        .yEntry,
                    unit->x, unit->y);
                if (DAT_DirectionAlgorithmState.distanceHigh <= KDD_TROOPS_NEAR_CAMPGROUND) {
                    int const troopValue = this->getValueOfTroopType((Map::Units::UnitType)unit->unitType);
                    DAT_TroopValueState.attackInfo.playerTotalTroopValueOfTroopsNearKeep[playerID] += troopValue;
                }
            }
        }

    }
}
}
