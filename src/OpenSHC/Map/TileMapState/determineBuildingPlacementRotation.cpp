#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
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

    // FUNCTION: STRONGHOLDCRUSADER 0x004FA000
    void TileMapState::determineBuildingPlacementRotation(int x, int y)
    {
        struct {
            int wallTileCount;
            int* wall;
            int walls[countof(DAT_TerrainDefinedData.footprintSideOffsets)];
        } sides;
        sides.wallTileCount = 0;
        this->field_0x554944 = 128;
        this->uiBuildingRotation = CD_UPPER_LIMIT;
        if (this->buildingPlacementFail) {
            return;
        }

        sides.wall = sides.walls;
        for (int rotation = 0; rotation < countof(sides.walls); ++rotation, ++sides.wall) {
            *sides.wall = 0;
            {
                int const tileY = DAT_TerrainDefinedData.footprintSideOffsets[rotation][0].y + y;
                if ((uint)(DAT_TerrainDefinedData.footprintSideOffsets[rotation][0].x + x) <= MC_MAP_XY_LIMIT_INCLUSIVE
                    && tileY >= 0 && tileY <= MC_MAP_XY_LIMIT_INCLUSIVE
                    && DAT_ViewportRenderState.validTiles[tileY * MC_MAP_XY_LIMIT
                           + DAT_TerrainDefinedData.footprintSideOffsets[rotation][0].x + x]
                        != 0
                    && (this->LogicLayer[DAT_ViewportRenderState.translationMatrix[tileY].addXgetTile
                            + DAT_TerrainDefinedData.footprintSideOffsets[rotation][0].x + x]
                           & L_WALL_OR_GATEHOUSE)
                        != 0
                    && (this->LogicLayer[DAT_ViewportRenderState.translationMatrix[tileY].addXgetTile
                            + DAT_TerrainDefinedData.footprintSideOffsets[rotation][0].x + x]
                           & (L_STOCKPILE | L_STAIRS))
                        == 0) {
                    sides.wallTileCount++;
                    *sides.wall = 1;
                }
            }
            {
                int const tileY = DAT_TerrainDefinedData.footprintSideOffsets[rotation][1].y + y;
                if ((uint)(DAT_TerrainDefinedData.footprintSideOffsets[rotation][1].x + x) <= MC_MAP_XY_LIMIT_INCLUSIVE
                    && tileY >= 0 && tileY <= MC_MAP_XY_LIMIT_INCLUSIVE
                    && DAT_ViewportRenderState.validTiles[tileY * MC_MAP_XY_LIMIT
                           + DAT_TerrainDefinedData.footprintSideOffsets[rotation][1].x + x]
                        != 0
                    && (this->LogicLayer[DAT_ViewportRenderState.translationMatrix[tileY].addXgetTile
                            + DAT_TerrainDefinedData.footprintSideOffsets[rotation][1].x + x]
                           & L_WALL_OR_GATEHOUSE)
                        != 0
                    && (this->LogicLayer[DAT_ViewportRenderState.translationMatrix[tileY].addXgetTile
                            + DAT_TerrainDefinedData.footprintSideOffsets[rotation][1].x + x]
                           & (L_STOCKPILE | L_STAIRS))
                        == 0) {
                    *sides.wall += 1;
                    sides.wallTileCount++;
                }
            }
            {
                int const tileY = DAT_TerrainDefinedData.footprintSideOffsets[rotation][2].y + y;
                if ((uint)(DAT_TerrainDefinedData.footprintSideOffsets[rotation][2].x + x) <= MC_MAP_XY_LIMIT_INCLUSIVE
                    && tileY >= 0 && tileY <= MC_MAP_XY_LIMIT_INCLUSIVE
                    && DAT_ViewportRenderState.validTiles[tileY * MC_MAP_XY_LIMIT
                           + DAT_TerrainDefinedData.footprintSideOffsets[rotation][2].x + x]
                        != 0
                    && (this->LogicLayer[DAT_ViewportRenderState.translationMatrix[tileY].addXgetTile
                            + DAT_TerrainDefinedData.footprintSideOffsets[rotation][2].x + x]
                           & L_WALL_OR_GATEHOUSE)
                        != 0
                    && (this->LogicLayer[DAT_ViewportRenderState.translationMatrix[tileY].addXgetTile
                            + DAT_TerrainDefinedData.footprintSideOffsets[rotation][2].x + x]
                           & (L_STOCKPILE | L_STAIRS))
                        == 0) {
                    *sides.wall += 1;
                    sides.wallTileCount++;
                }
            }
            {
                int const tileY = DAT_TerrainDefinedData.footprintSideOffsets[rotation][3].y + y;
                if ((uint)(DAT_TerrainDefinedData.footprintSideOffsets[rotation][3].x + x) <= MC_MAP_XY_LIMIT_INCLUSIVE
                    && tileY >= 0 && tileY <= MC_MAP_XY_LIMIT_INCLUSIVE
                    && DAT_ViewportRenderState.validTiles[tileY * MC_MAP_XY_LIMIT
                           + DAT_TerrainDefinedData.footprintSideOffsets[rotation][3].x + x]
                        != 0
                    && (this->LogicLayer[DAT_ViewportRenderState.translationMatrix[tileY].addXgetTile
                            + DAT_TerrainDefinedData.footprintSideOffsets[rotation][3].x + x]
                           & L_WALL_OR_GATEHOUSE)
                        != 0
                    && (this->LogicLayer[DAT_ViewportRenderState.translationMatrix[tileY].addXgetTile
                            + DAT_TerrainDefinedData.footprintSideOffsets[rotation][3].x + x]
                           & (L_STOCKPILE | L_STAIRS))
                        == 0) {
                    *sides.wall += 1;
                    sides.wallTileCount++;
                }
            }
        }

        this->uiBuildingRotation = CD_UPPER_LIMIT;
        if (sides.walls[0] == 4 && sides.walls[3] == 4) {
            this->uiBuildingRotation = CD_NORTHWEST;
        } else if (sides.walls[0] == 4 && sides.walls[1] == 4) {
            this->uiBuildingRotation = CD_NORTHEAST;
        } else if (sides.walls[2] == 4 && sides.walls[3] == 4) {
            this->uiBuildingRotation = CD_SOUTHWEST;
        } else if (sides.walls[2] == 4 && sides.walls[1] == 4) {
            this->uiBuildingRotation = CD_SOUTHEAST;
        } else if (sides.walls[0] == 4) {
            this->uiBuildingRotation = CD_NORTH;
        } else if (sides.walls[1] == 4) {
            this->uiBuildingRotation = CD_EAST;
        } else if (sides.walls[2] == 4) {
            this->uiBuildingRotation = CD_SOUTH;
        } else if (sides.walls[3] == 4) {
            this->uiBuildingRotation = CD_WEST;
        }

        int relative;
        if (this->uiBuildingRotation != CD_UPPER_LIMIT) {
            relative = this->uiBuildingRotation - this->mapOrientation;
            if (relative < 0) {
                this->field_0x554944 = (relative + CD_UPPER_LIMIT) * 16;
                return;
            }
        } else {
            relative = CD_UPPER_LIMIT;
        }
        this->field_0x554944 = relative * 16;
    }

}
}
