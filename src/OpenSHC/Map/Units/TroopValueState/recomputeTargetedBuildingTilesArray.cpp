#include "../TroopValueState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00519C40
        // FUNCTION: STRONGHOLDCRUSADER 0x005198C0
        void TroopValueState::recomputeTargetedBuildingTilesArray(int playerID)
        {
            DAT_TroopValueState.attackInfo.targetedBuildingTilesArraySize = 0;
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(DAT_TroopValueState.attackInfo.targetedBuildingTilesArray),
                0, DAT_TroopValueState.attackInfo.targetedBuildingTilesArray);
            for (int unitID = 1; unitID < DAT_UnitsState.maxUnitCount; ++unitID) {
                if (DAT_UnitsState.units[unitID].logicalState == Map::Units::ULS_NORMAL
                    && DAT_UnitsState.units[unitID].isSelectable_OR_matchTime
                    && DAT_UnitsState.units[unitID].owner == playerID
                    && DAT_UnitsState.units[unitID].targetedBuildingTile
                    && DAT_UnitsState.units[unitID].unitType != Map::Units::UT_A_SLAVE) {
                    DAT_TroopValueState.attackInfo
                        .targetedBuildingTilesArray[DAT_TroopValueState.attackInfo.targetedBuildingTilesArraySize]
                        = DAT_UnitsState.units[unitID].targetedBuildingTile;
                    ++DAT_TroopValueState.attackInfo.targetedBuildingTilesArraySize;
                    if (countof(DAT_TroopValueState.attackInfo.targetedBuildingTilesArray)
                        <= DAT_TroopValueState.attackInfo.targetedBuildingTilesArraySize) {
                        break;
                    }
                }
            }
        }

    }
}
}
