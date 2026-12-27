#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/LogicHelpers/MiscDisplay.hpp"

#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_PLAIN1_AND_FARM;
    using OpenSHC::Map::LogicHelpers::MD_BUILDING_TILES;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004FAD50
    // FUNCTION: STRONGHOLDCRUSADER 0x004FA9D0
    void TileMapState::markBuildingFootprintFlag(int x, int y, int buildingSize)
    {
        int buildingSizeTileIndex = 0;

        do {
            this->getBuildingSizeIndexMappingData(buildingSizeTileIndex, buildingSize);
            buildingSizeTileIndex++;
            int tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + y].addXgetTile + this->buildingX + x;
            this->LogicLayer[tile] |= L_PLAIN1_AND_FARM;
            this->MiscDisplayLayer[tile] &= ~MD_BUILDING_TILES;
        } while (buildingSizeTileIndex < this->constructionTileCount);
    }

}
}
