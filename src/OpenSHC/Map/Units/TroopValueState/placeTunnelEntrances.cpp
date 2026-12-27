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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051B8F0
        // FUNCTION: STRONGHOLDCRUSADER 0x0051B570
        int TroopValueState::placeTunnelEntrances(int tribeID)
        {
            int const unitID = DAT_TribesState.tribes[tribeID].selectionTargetUnitID;
            int const tentPointIndex = DAT_PathFindingState.algFindAttackAngle(
                200, DAT_UnitsState.units[unitID].x, DAT_UnitsState.units[unitID].y, tribeID);
            if (tentPointIndex) {
                short const previousSiegeIndex = DAT_TribesState.tribes[tribeID].tentPointIndex;
                int const tribeUID = DAT_TribesState.tribes[tribeID].uid;
                DAT_TribesState.tribes[tribeID].oldTentPointIndex = previousSiegeIndex;
                DAT_TroopValueState.attackInfo.tentPointsValues[previousSiegeIndex].tribeID = 0;
                DAT_TroopValueState.attackInfo.tentPointsValues[previousSiegeIndex].tribeUID = 0;
                int const tentPointY = DAT_TroopValueState.attackInfo.tentPointsValues[tentPointIndex].y;
                DAT_TroopValueState.attackInfo.tentPointsValues[tentPointIndex].tribeUID = tribeUID;
                int const playerID = DAT_TribesState.tribes[tribeID].owner;
                DAT_TroopValueState.attackInfo.tentPointsValues[tentPointIndex].tribeID = tribeID;
                DAT_TroopValueState.attackInfo.tentPointsValues[tentPointIndex].claimCooldown = APCL_COOLDOWN;
                int const tentPointX = DAT_TroopValueState.attackInfo.tentPointsValues[tentPointIndex].x;
                DAT_TribesState.tribes[tribeID].tentPointIndex = tentPointIndex;
                DAT_TileMapState.placeBuilding(
                    playerID, tentPointX - 1, tentPointY - 1, Map::M_MAPPER_TUNNEL_CONSTRUCTION, 3, 15);
                int const buildingID = DAT_TileMapState.placedBuildingID;
                if (buildingID <= 0) {
                    return 0;
                }
                DAT_BuildingsState.buildings[buildingID].attackWave = DAT_TribesState.tribes[tribeID].attackWave;
                DAT_TribesState.giveTribeAnInstruction(
                    tribeID, UIT_DIG_TUNNEL, buildingID, DAT_BuildingsState.buildings[buildingID].uid, 0);
                return tentPointIndex;
            }
            return 0;
        }

    }
}
}
