#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

#include <stdlib.h>

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00410600
        // FUNCTION: STRONGHOLDCRUSADER 0x004105F0
        BOOLEnum BuildingsState::canUnitReachAdjacentTile(int param_1, int param_2)
        {
            int const row = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[param_1];
            int const unitArea = DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[param_2].tile];
            int const height = DAT_TileMapState.HeightLayer[param_1];
            if (DAT_UnitsState.selectionContainsOnlyArabAssassins()) {
                return FALSE;
            }
            for (int direction = 0; direction < 8; ++direction) {
                int const area
                    = DAT_TileMapState
                          .PathConnectionLayer[DAT_TileMapState.directionTranslationMatrix[row][direction] + param_1];
                // The original compares the height of param_1 with itself, not with the neighbouring tile.
                if (abs(height - DAT_TileMapState.HeightLayer[param_1]) < 16 && area != 0
                    && DAT_PathFindingState.calculateCanPlayerUnitsNavigateToAreaFromArea(
                           DAT_UnitsState.units[param_2].owner, unitArea, area, DAT_UnitsState.canAUnitClimb())
                        != 0) {
                    return TRUE;
                }
            }
            return FALSE;
        }

    }
}
}
