#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051D630
        // FUNCTION: STRONGHOLDCRUSADER 0x0051D2B0
        void TroopValueState::decideAndExecuteTribeAttackAction(int tribeID)
        {
            int const targetUnitID = DAT_TribesState.tribes[tribeID].selectionTargetUnitID;
            int const enemyBuildingID
                = DAT_PathFindingState.findNearestEnemyBuildingWithinDistance(DAT_TribesState.tribes[tribeID].owner,
                    DAT_UnitsState.units[targetUnitID].x, DAT_UnitsState.units[targetUnitID].y, AISD_ENEMY_BUILDING);
            int const enemyUnitID
                = DAT_PathFindingState.findNearestEnemyUnitWithinDistance(DAT_TribesState.tribes[tribeID].owner,
                    DAT_UnitsState.units[targetUnitID].x, DAT_UnitsState.units[targetUnitID].y, AISD_ENEMY_UNIT);
            if (enemyBuildingID && (SEC_RNG.currentNumber2 & 1)) {
                DAT_TribesState.giveTribeAnInstruction(tribeID, Map::Units::UIT_ATTACK_BUILDING, enemyBuildingID,
                    DAT_BuildingsState.buildings[enemyBuildingID].uid, 0);
                return;
            }
            if (enemyUnitID && (SEC_RNG.currentNumber2 & 1)) {
                DAT_TribesState.giveTribeAnInstruction(
                    tribeID, Map::Units::UIT_UNIT_ATTACK_UNIT, enemyUnitID, DAT_UnitsState.units[enemyUnitID].uid, 0);
                return;
            }
            DAT_TribesState.giveTribeAnInstruction(tribeID, Map::Units::UIT_NO_TARGET, 0, 0, 0);
            DAT_BuildingsState.updatePathLinkageTileMap(1);
            int targetTile = DAT_PathFindingState.findBestAttackTileByPathCost(DAT_UnitsState.units[targetUnitID].x,
                DAT_UnitsState.units[targetUnitID].y, DAT_UnitsState.units[targetUnitID].owner, AISD_ATTACK_TILE_NEAR);
            if (targetTile <= 0) {
                targetTile = DAT_PathFindingState.findBestAttackTileByPathCost(DAT_UnitsState.units[targetUnitID].x,
                    DAT_UnitsState.units[targetUnitID].y, DAT_UnitsState.units[targetUnitID].owner,
                    AISD_ATTACK_TILE_MIDDLE);
                if (targetTile <= 0) {
                    targetTile = DAT_PathFindingState.findBestAttackTileByPathCost(DAT_UnitsState.units[targetUnitID].x,
                        DAT_UnitsState.units[targetUnitID].y, DAT_UnitsState.units[targetUnitID].owner,
                        AISD_ATTACK_TILE_FAR);
                }
            }
            DAT_BuildingsState.updatePathLinkageTileMap(0);
            if (0 < targetTile) {
                DAT_TribesState.giveTribeMoveInstruction(tribeID,
                    targetTile
                        - DAT_ViewportRenderState
                            .translationMatrix[DAT_ViewportRenderState.tileTranslationMatrix_YComponent[targetTile]]
                            .addXgetTile,
                    DAT_ViewportRenderState.tileTranslationMatrix_YComponent[targetTile], 0, 0,
                    Map::Units::Instructions::UMSE_0);
            }
        }

    }
}
}
