#include "../ViewportRenderState.func.hpp"

#include "OpenSHC/Map/MapConstants.hpp"

namespace OpenSHC {
namespace Rendering {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004E6110
    // FUNCTION: STRONGHOLDCRUSADER 0x004E5D80
    void ViewportRenderState::setupMouseTileXYFromFlatTile()
    {
        this->viewportState.mouseTileX = 0;
        for (this->viewportState.mouseTileY = 0; this->viewportState.mouseTileY < Map::MC_MAP_XY_LIMIT;
            this->viewportState.mouseTileY++) {
            if (this->viewportState.mouseFlatTile
                < this->translationMatrix[this->viewportState.mouseTileY + 1].firstTileOfRow) {
                break;
            }
        }

        this->viewportState.mouseTileX = this->viewportState.mouseFlatTile
            - this->translationMatrix[this->viewportState.mouseTileY].firstTileOfRow;
        this->viewportState.mouseTileX += this->translationMatrix[this->viewportState.mouseTileY].distanceToCenter;
    }

}
}
