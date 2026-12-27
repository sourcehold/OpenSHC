#include "../UnitsState.func.hpp"

#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053DD20
        // FUNCTION: STRONGHOLDCRUSADER 0x0053D900
        void UnitsState::exitLadder(int unitID)
        {
            int _previousTile = this->units[unitID].field_0x60;
            this->units[unitID].vanish = 0;
            this->units[unitID].usingTeleport = 0;
            this->units[unitID].ladderStepProgress = 0;
            this->units[unitID].renderBatchMode = 0;
            this->units[unitID].stepProgress = 8;
            this->setupUnitSharingTileIDs(unitID, _previousTile);
            this->units[unitID].field_0x60 = 0;
            this->setupUnitSharingCurrentTilePosition(unitID);
            this->units[unitID].x = this->units[unitID].mimicCurrentXPosition;
            this->units[unitID].y = this->units[unitID].mimicCurrentYPosition;
            this->units[unitID].tile = this->units[unitID].mimicCurrentXPosition
                + DAT_ViewportRenderState.translationMatrix[this->units[unitID].mimicCurrentYPosition].addXgetTile;
            this->units[unitID].microXPosition = this->units[unitID].mimicCurrentXPosition * 8 + 4;
            this->units[unitID].microYPosition = this->units[unitID].mimicCurrentYPosition * 8 + 4;
            this->updateMicroPosition(unitID);
            this->commitPendingUnitPosition(unitID);
        }

    }
}
}
