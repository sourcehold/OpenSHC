#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053ED20
        // FUNCTION: STRONGHOLDCRUSADER 0x0053E900
        void UnitsState::setPositionOfUnit(int unitID, int x, int y, undefined4 height)
        {
            if (x < 0 || x > MC_MAP_XY_LIMIT_INCLUSIVE || y < 0 || y > MC_MAP_XY_LIMIT_INCLUSIVE) {
                return;
            }
            if (DAT_ViewportRenderState.validTiles[y * MC_MAP_XY_LIMIT + x] == 0) {
                return;
            }
            this->units[unitID].currentIndexInPathPlan = 0;
            this->units[unitID].movementStatus = 0;
            this->units[unitID].enteredNextTile = FALSE;
            this->units[unitID].stepProgress = 8;
            this->setupUnitSharingCurrentTilePosition(unitID);
            this->units[unitID].microXPosition = x * 8 + 4;
            this->units[unitID].microYPosition = y * 8 + 4;
            this->units[unitID].terrainOrClimbHeight = height;
            this->units[unitID].mimicCurrentXPosition = x;
            this->units[unitID].x = x;
            this->units[unitID].mimicCurrentYPosition = y;
            this->units[unitID].y = y;
            this->units[unitID].tile
                = this->units[unitID].x + DAT_ViewportRenderState.translationMatrix[this->units[unitID].y].addXgetTile;
            this->commitPendingUnitPosition(unitID);
            this->updateMicroPosition(unitID);
        }

    }
}
}
