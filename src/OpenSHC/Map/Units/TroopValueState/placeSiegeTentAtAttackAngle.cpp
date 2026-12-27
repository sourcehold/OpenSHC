#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051B690
        // FUNCTION: STRONGHOLDCRUSADER 0x0051B310
        int TroopValueState::placeSiegeTentAtAttackAngle(int tribeID, MappersEnum commandBuildingType)
        {
            int const targetUnitID = DAT_TribesState.tribes[tribeID].selectionTargetUnitID;
            int const attackLocationIndex = DAT_PathFindingState.algFindAttackAngle(
                200, DAT_UnitsState.units[targetUnitID].x, DAT_UnitsState.units[targetUnitID].y, tribeID);
            if (attackLocationIndex) {
                short const previousSiegeIndex = DAT_TribesState.tribes[tribeID].tentPointIndex;
                int const tribeUID = DAT_TribesState.tribes[tribeID].uid;
                DAT_TribesState.tribes[tribeID].oldTentPointIndex = previousSiegeIndex;
                DAT_TroopValueState.attackInfo.tentPointsValues[previousSiegeIndex].tribeID = 0;
                DAT_TroopValueState.attackInfo.tentPointsValues[previousSiegeIndex].tribeUID = 0;
                DAT_TroopValueState.attackInfo.tentPointsValues[attackLocationIndex].tribeUID = tribeUID;
                int const y = DAT_TroopValueState.attackInfo.tentPointsValues[attackLocationIndex].y;
                int const x = DAT_TroopValueState.attackInfo.tentPointsValues[attackLocationIndex].x;
                DAT_TroopValueState.attackInfo.tentPointsValues[attackLocationIndex].tribeID = tribeID;
                DAT_TroopValueState.attackInfo.tentPointsValues[attackLocationIndex].claimCooldown = APCL_COOLDOWN;
                int const playerID = DAT_TribesState.tribes[tribeID].owner;
                DAT_TribesState.tribes[tribeID].tentPointIndex = attackLocationIndex;
                DAT_TileMapState.placeBuilding(playerID, x - 1, y - 1, commandBuildingType, 3, 15);
                int const buildingID = DAT_TileMapState.placedBuildingID;
                DAT_BuildingsState.buildings[DAT_TileMapState.placedBuildingID].attackWave
                    = DAT_TribesState.tribes[tribeID].attackWave;
                DAT_TribesState.giveTribeAnInstruction(tribeID, Map::Units::UIT_ASSIGN_ENGINEERS_TO_BUILDING,
                    buildingID, DAT_BuildingsState.buildings[buildingID].uid, 0);
                return attackLocationIndex;
            }
            return 0;
        }

    }
}
}
