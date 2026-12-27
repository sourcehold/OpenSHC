#include "../TribesState.func.hpp"

#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Algorithms/XYPair.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"

#include "OpenSHC/Globals/DAT_UnitSelectionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052AA60
        // FUNCTION: STRONGHOLDCRUSADER 0x0052A640
        void TribesState::moveTribeToNearbyClearTile(int tribeID)
        {
            int const _targetUnitID = this->tribes[tribeID].selectionTargetUnitID;
            uint const x0 = DAT_UnitsState.units[_targetUnitID].x;
            uint const y0 = DAT_UnitsState.units[_targetUnitID].y;
            for (int candidate = 0; candidate < countof(DAT_UnitSelectionDefinedData.nearbyTileOffsets); ++candidate) {
                uint const x1 = DAT_UnitSelectionDefinedData.nearbyTileOffsets[candidate].x + x0;
                uint const y1 = DAT_UnitSelectionDefinedData.nearbyTileOffsets[candidate].y + y0;
                if (DAT_ViewportRenderState.xyAreValid(x1, y1)
                    && this->isTribePathToDestinationClear(tribeID, x0, y0, x1, y1) != 0) {
                    this->giveTribeMoveInstruction(tribeID, x1, y1, 0, 0, Map::Units::Instructions::UMSE_0);
                    return;
                }
            }
        }

    }
}
}
