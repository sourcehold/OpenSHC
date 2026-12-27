#include "../TileMapState.func.hpp"

#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_STAIRS;
    using OpenSHC::Map::LogicHelpers::L_STOCKPILE;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;

    using OpenSHC::Map::Enums::CD_EAST;
    using OpenSHC::Map::Enums::CD_NORTH;
    using OpenSHC::Map::Enums::CD_NORTHEAST;
    using OpenSHC::Map::Enums::CD_NORTHWEST;
    using OpenSHC::Map::Enums::CD_SOUTH;
    using OpenSHC::Map::Enums::CD_SOUTHEAST;
    using OpenSHC::Map::Enums::CD_SOUTHWEST;
    using OpenSHC::Map::Enums::CD_UPPER_LIMIT;
    using OpenSHC::Map::Enums::CD_WEST;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004FA380
    // FUNCTION: STRONGHOLDCRUSADER 0x004FA000
    void TileMapState::determineBuildingPlacementRotation(int x, int y)
    {
        int walls[countof(DAT_TerrainDefinedData.footprintSideOffsets)];
        int wallTileCount = 0;
        this->field_0x554944 = 128;
        this->uiBuildingRotation = CD_UPPER_LIMIT;
        if (this->buildingPlacementFail) {
            return;
        }

        // Count the wall and gatehouse tiles along each of the four sides of the footprint.
        for (int rotation = 0; rotation < countof(walls); ++rotation) {
            walls[rotation] = 0;
            for (int i = 0; i < countof(DAT_TerrainDefinedData.footprintSideOffsets[rotation]); ++i) {
                if (DAT_ViewportRenderState.xyAreValid(DAT_TerrainDefinedData.footprintSideOffsets[rotation][i].x + x,
                        DAT_TerrainDefinedData.footprintSideOffsets[rotation][i].y + y)) {
                    int const tile
                        = DAT_ViewportRenderState
                              .translationMatrix[DAT_TerrainDefinedData.footprintSideOffsets[rotation][i].y + y]
                              .addXgetTile
                        + DAT_TerrainDefinedData.footprintSideOffsets[rotation][i].x + x;
                    if ((this->LogicLayer[tile] & L_WALL_OR_GATEHOUSE) != 0
                        && (this->LogicLayer[tile] & (L_STOCKPILE | L_STAIRS)) == 0) {
                        walls[rotation]++;
                        wallTileCount++;
                    }
                }
            }
        }

        this->uiBuildingRotation = CD_UPPER_LIMIT;
        if (walls[0] == 4 && walls[3] == 4) {
            this->uiBuildingRotation = CD_NORTHWEST;
        } else if (walls[0] == 4 && walls[1] == 4) {
            this->uiBuildingRotation = CD_NORTHEAST;
        } else if (walls[2] == 4 && walls[3] == 4) {
            this->uiBuildingRotation = CD_SOUTHWEST;
        } else if (walls[2] == 4 && walls[1] == 4) {
            this->uiBuildingRotation = CD_SOUTHEAST;
        } else if (walls[0] == 4) {
            this->uiBuildingRotation = CD_NORTH;
        } else if (walls[1] == 4) {
            this->uiBuildingRotation = CD_EAST;
        } else if (walls[2] == 4) {
            this->uiBuildingRotation = CD_SOUTH;
        } else if (walls[3] == 4) {
            this->uiBuildingRotation = CD_WEST;
        } else if (wallTileCount == 0) {
            // both arms store the same: the original counts wallTileCount and has no other reader for it
            this->uiBuildingRotation = CD_UPPER_LIMIT;
        } else {
            this->uiBuildingRotation = CD_UPPER_LIMIT;
        }

        int relative;
        if (this->uiBuildingRotation != CD_UPPER_LIMIT) {
            relative = this->uiBuildingRotation - this->mapOrientation;
            if (relative < 0) {
                relative += CD_UPPER_LIMIT;
            }
        } else {
            relative = CD_UPPER_LIMIT;
        }
        this->field_0x554944 = relative * 16;
    }

}
}
