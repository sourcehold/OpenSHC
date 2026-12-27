#include "../TileMapState.func.hpp"

#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_PLAIN1_AND_FARM;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004FB0A0
    // FUNCTION: STRONGHOLDCRUSADER 0x004FAD20
    void TileMapState::unmarkBuildingFootprintFlag(int x, int y, int buildingSize)
    {
        int buildingSizeTileIndex = 0;
        do {
            this->getBuildingSizeIndexMappingData(buildingSizeTileIndex, buildingSize);
            buildingSizeTileIndex++;
            int tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
            this->LogicLayer[tile] &= ~L_PLAIN1_AND_FARM;
        } while (buildingSizeTileIndex < this->constructionTileCount);
    }

}
}
