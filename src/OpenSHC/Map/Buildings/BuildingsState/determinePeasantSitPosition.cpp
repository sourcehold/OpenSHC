#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040F470
        // FUNCTION: STRONGHOLDCRUSADER 0x0040F460
        BOOLEnum BuildingsState::determinePeasantSitPosition(int campfireID, int availablePeasants)
        {
            if (availablePeasants >= 24) {
                availablePeasants = 23;
            }
            int const centerX = DAT_BuildingsState.buildings[campfireID].x + 3;
            int const centerY = DAT_BuildingsState.buildings[campfireID].y + 3;
            int const tile = DAT_BuildingsState.buildings[campfireID].tileRefs[availablePeasants];
            int const y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
            int const x = tile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile;
            this->campfireSpotY = y;
            this->campfireSpotX = x;
            DAT_DirectionAlgorithmState.calculatePreferredRelativeOrientation(x, y, centerX, centerY);
            this->campfireSpotOrientation = DAT_DirectionAlgorithmState.orientation;
            return TRUE;
        }

    }
}
}
