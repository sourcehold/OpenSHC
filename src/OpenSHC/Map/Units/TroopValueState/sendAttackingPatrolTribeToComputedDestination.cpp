#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051D450
        // FUNCTION: STRONGHOLDCRUSADER 0x0051D0D0
        void TroopValueState::sendAttackingPatrolTribeToComputedDestination(int tribeID)
        {
            int const targetUnitID = DAT_TribesState.tribes[tribeID].selectionTargetUnitID;
            DAT_BuildingsState.updatePathLinkageTileMap(1);
            int destinationTile = DAT_PathFindingState.findReachableTileAtCastleDistance(
                DAT_UnitsState.units[targetUnitID].x, DAT_UnitsState.units[targetUnitID].y,
                DAT_UnitsState.units[targetUnitID].owner, AISD_CASTLE_TILE_NEAR, 1);
            if (destinationTile <= 0) {
                destinationTile = DAT_PathFindingState.findReachableTileAtCastleDistance(
                    DAT_UnitsState.units[targetUnitID].x, DAT_UnitsState.units[targetUnitID].y,
                    DAT_UnitsState.units[targetUnitID].owner, AISD_CASTLE_TILE_MIDDLE, 1);
                if (destinationTile <= 0) {
                    destinationTile = DAT_PathFindingState.findReachableTileAtCastleDistance(
                        DAT_UnitsState.units[targetUnitID].x, DAT_UnitsState.units[targetUnitID].y,
                        DAT_UnitsState.units[targetUnitID].owner, AISD_CASTLE_TILE_FAR, 1);
                }
            }
            DAT_BuildingsState.updatePathLinkageTileMap(0);
            if (0 < destinationTile) {
                DAT_TribesState.giveTribeMoveInstruction(tribeID,
                    destinationTile
                        - DAT_ViewportRenderState
                            .translationMatrix[DAT_ViewportRenderState
                                    .tileTranslationMatrix_YComponent[destinationTile]]
                            .addXgetTile,
                    DAT_ViewportRenderState.tileTranslationMatrix_YComponent[destinationTile], 0, 0,
                    Map::Units::Instructions::UMSE_0);
            }
        }

    }
}
}
