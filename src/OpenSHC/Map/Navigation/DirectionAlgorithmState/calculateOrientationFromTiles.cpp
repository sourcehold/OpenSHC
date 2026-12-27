#include "../DirectionAlgorithmState.func.hpp"

#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046CBC0
        // FUNCTION: STRONGHOLDCRUSADER 0x0046C9A0
        void DirectionAlgorithmState::calculateOrientationFromTiles(int fromTile, int toTile)
        {
            int const fromY = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[fromTile];
            int const toY = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[toTile];
            this->calculateOrientation(fromTile - DAT_ViewportRenderState.translationMatrix[fromY].addXgetTile, fromY,
                toTile - DAT_ViewportRenderState.translationMatrix[toY].addXgetTile, toY);
        }

    }
}
}
