#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"

#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Enums::CD_UPPER_LIMIT;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004FBAF0
    // FUNCTION: STRONGHOLDCRUSADER 0x004FB770
    void TileMapState::applyRockGraphicsToFootprint(int rockID)
    {
        int rockX = DAT_LandscapeState.rocks[rockID].x;
        int rockY = DAT_LandscapeState.rocks[rockID].y;
        int orientation = DAT_LandscapeState.rocks[rockID].orientation + this->mapOrientation;
        int index = 0;
        if (orientation >= CD_UPPER_LIMIT) {
            orientation -= CD_UPPER_LIMIT;
        }
        int size = DAT_LandscapeState.rocks[rockID].size;
        int surface = (orientation / 2) * size * size;

        do {
            this->getBuildingSizeIndexMappingData(index, DAT_LandscapeState.rocks[rockID].size);
            int tile = DAT_ViewportRenderState.translationMatrix[this->buildingY + rockY].addXgetTile + rockX
                + this->buildingX;
            if ((this->LogicLayer[tile] & L_WALL_OR_GATEHOUSE) == 0) {
                if (!this->disableElevationRendering) {
                    this->GfxLayer[tile] = GMFirstPictureIndex[DAT_LandscapeState.rocks[rockID].rockGmID]
                        + DAT_LandscapeState.rocks[rockID].gfx + this->buildingOrientedPartIndex + surface - 1;
                } else if (DAT_LandscapeState.rocks[rockID].size == 1) {
                    this->GfxLayer[tile] = GMFirstPictureIndex[DAT_LandscapeState.rocks[rockID].rockGmID]
                        + DAT_LandscapeState.rocks[rockID].gfx + this->buildingOrientedPartIndex + surface - 1;
                } else {
                    this->GfxLayer[tile]
                        = DAT_LandscapeState.getRandomRockImageOffset((DAT_TileMapState.RandomLayer[tile] & 3) + 1)
                        + GMFirstPictureIndex[DAT_LandscapeState.rocks[rockID].rockGmID] + surface - 1;
                }
            }
            index++;
        } while (index < this->constructionTileCount);
    }

}
}
