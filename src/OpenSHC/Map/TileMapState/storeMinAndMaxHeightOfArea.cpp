#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F9D00
    // FUNCTION: STRONGHOLDCRUSADER 0x004F9980
    void TileMapState::storeMinAndMaxHeightOfArea(uint x, uint y, int buildingWidthAndHeight)
    {
        this->buildingMinHeight = 1000;
        this->buildingMaxHeight = 0;
        if (!DAT_ViewportRenderState.xyAreValid(x, y)) {
            return;
        }

        int buildingSizeTileIndex = 0;
        do {
            this->getBuildingSizeIndexMappingData(buildingSizeTileIndex, buildingWidthAndHeight);
            uint footprintY = this->buildingY + y;
            uint footprintX = this->buildingX + x;
            if (DAT_ViewportRenderState.xyAreValid(footprintX, footprintY)) {
                int const height = this->HeightLayer[DAT_ViewportRenderState.translationMatrix[footprintY].addXgetTile
                    + this->buildingX + x];
                if (height > this->buildingMaxHeight) {
                    this->buildingMaxHeight = height;
                }
                if (height < this->buildingMinHeight) {
                    this->buildingMinHeight = height;
                }
            }
            buildingSizeTileIndex++;
        } while (buildingSizeTileIndex < this->constructionTileCount);
    }

}
}
