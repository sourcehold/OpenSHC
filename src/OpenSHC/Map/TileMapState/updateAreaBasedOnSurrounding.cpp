#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004FADB0
    // FUNCTION: STRONGHOLDCRUSADER 0x004FAA30
    void TileMapState::updateAreaBasedOnSurrounding(int x, int y, int buildingSize)
    {
        int buildingSizeTileIndex = 0;
        int area = DAT_BuildingsState.findAccessibleAreaNearBuildingLocation(x, y, buildingSize);

        do {
            this->getBuildingSizeIndexMappingData(buildingSizeTileIndex, buildingSize);
            int tileUnk
                = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
            if (this->PathConnectionLayer[tileUnk] == 0) {
                this->PathConnectionLayer[tileUnk] = area;
            }
            buildingSizeTileIndex++;
        } while (buildingSizeTileIndex < this->constructionTileCount);
    }

}
}
