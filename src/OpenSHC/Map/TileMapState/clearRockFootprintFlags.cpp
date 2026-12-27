#include "../TileMapState.func.hpp"

#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_ROCKY;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004FBCF0
    // FUNCTION: STRONGHOLDCRUSADER 0x004FB970
    void TileMapState::clearRockFootprintFlags(int rockID)
    {
        int const rockX = DAT_LandscapeState.rocks[rockID].x;
        int const rockY = DAT_LandscapeState.rocks[rockID].y;
        int buildingSizeTileIndex = 0;
        do {
            this->getBuildingSizeIndexMappingData(buildingSizeTileIndex, DAT_LandscapeState.rocks[rockID].size);
            int const tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + rockY].addXgetTile
                + this->buildingX + rockX;
            buildingSizeTileIndex++;
            this->LogicLayer[tile] &= ~L_ROCKY;
            this->OrganismLayer[tile] = 0;
        } while (buildingSizeTileIndex < this->constructionTileCount);
    }

}
}
