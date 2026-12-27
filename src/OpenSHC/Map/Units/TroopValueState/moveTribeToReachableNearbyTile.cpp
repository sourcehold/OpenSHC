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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051D540
        // FUNCTION: STRONGHOLDCRUSADER 0x0051D1C0
        void TroopValueState::moveTribeToReachableNearbyTile(int tribeID)
        {
            int const unitID = DAT_TribesState.tribes[tribeID].selectionTargetUnitID;
            DAT_BuildingsState.updatePathLinkageTileMap(1);
            int tile = DAT_PathFindingState.findReachableTileAtCastleDistance(DAT_UnitsState.units[unitID].x,
                DAT_UnitsState.units[unitID].y, DAT_UnitsState.units[unitID].owner, AISD_CASTLE_TILE_NEAR, 0);
            if (tile <= 0) {
                tile = DAT_PathFindingState.findReachableTileAtCastleDistance(DAT_UnitsState.units[unitID].x,
                    DAT_UnitsState.units[unitID].y, DAT_UnitsState.units[unitID].owner, AISD_CASTLE_TILE_MIDDLE, 0);
                if (tile <= 0) {
                    tile = DAT_PathFindingState.findReachableTileAtCastleDistance(DAT_UnitsState.units[unitID].x,
                        DAT_UnitsState.units[unitID].y, DAT_UnitsState.units[unitID].owner, AISD_CASTLE_TILE_FAR, 0);
                }
            }
            DAT_BuildingsState.updatePathLinkageTileMap(0);
            if (0 < tile) {
                DAT_TribesState.giveTribeMoveInstruction(tribeID,
                    tile
                        - DAT_ViewportRenderState
                            .translationMatrix[DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile]]
                            .addXgetTile,
                    DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile], 0, 0,
                    Map::Units::Instructions::UMSE_0);
            }
        }

    }
}
}
