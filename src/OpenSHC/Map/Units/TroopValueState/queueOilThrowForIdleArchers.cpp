#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051C7F0
        // FUNCTION: STRONGHOLDCRUSADER 0x0051C470
        void TroopValueState::queueOilThrowForIdleArchers()
        {
            for (int unitID = 1; unitID < DAT_UnitsState.maxUnitCount; ++unitID) {
                if (DAT_UnitsState.units[unitID].logicalState == Map::Units::ULS_INVISIBLE) {
                    continue;
                }
                BOOLEnum const isAIPlayerWithKeep = this->getPlayerNot1AndHasKeep(DAT_UnitsState.units[unitID].owner);
                if (!isAIPlayerWithKeep || DAT_UnitsState.units[unitID].unitType != Map::Units::UT_E_ENGINEER
                    || DAT_UnitsState.units[unitID].dying != 0
                    || DAT_UnitsState.units[unitID].state.engineer != Map::Units::States::USEN_HOLDING_OIL_POT) {
                    continue;
                }
                int radius = AOT_AI_RADIUS;
                if (AOT_HIGH_GROUND_HEIGHT < DAT_UnitsState.units[unitID].terrainOrClimbHeight) {
                    radius = AOT_AI_RADIUS_HIGH_GROUND;
                }
                DAT_PathFindingState.computeTotalUnitsWithinDistance(
                    DAT_TroopValueState.attackInfo.defendingPlayerID, 0, 0, DAT_UnitsState.units[unitID].tile, radius);
                if (DAT_PathFindingState.ALGO_TotalTroopValue < AOT_AI_MIN_TROOP_VALUE
                    || DAT_PathFindingState.ALGO_TotalTroopCount < AOT_AI_MIN_TROOP_COUNT
                    || !DAT_PathFindingState.firstFoundUnitID) {
                    continue;
                }
                int const targetUnitID = DAT_PathFindingState.firstFoundUnitID;
                DAT_UnitsState.units[unitID].targetingType = Map::Units::UIT_THROW_OIL;
                DAT_UnitsState.units[unitID].attackAtTileX = DAT_UnitsState.units[targetUnitID].x;
                DAT_UnitsState.units[unitID].attackAtTileY = DAT_UnitsState.units[targetUnitID].y;
                DAT_UnitsState.units[unitID].animationFrame = 4;
            }
        }

    }
}
}
