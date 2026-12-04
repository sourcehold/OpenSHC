#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_STAIRS;
    using OpenSHC::Map::LogicHelpers::L_STOCKPILEUnk;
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
        int volatile wallTileCount = 0;
        this->field_0x554944 = 128;
        this->uiBuildingRotation = CD_UPPER_LIMIT;
        if (this->buildingPlacementFail) {
            return;
        }

        int walls[countof(DAT_TerrainDefinedData::instance.footprintSideOffsets)];
        int* volatile wall = walls;
        for (int rotation = 0; rotation < countof(walls); rotation++, wall++) {
            *wall = 0;
            {
                int const tileY = DAT_TerrainDefinedData::instance.footprintSideOffsets[rotation][0].y + y;
                if ((uint)(DAT_TerrainDefinedData::instance.footprintSideOffsets[rotation][0].x + x)
                        <= MC_MAP_XY_LIMIT_INCLUSIVE
                    && tileY >= 0 && tileY <= MC_MAP_XY_LIMIT_INCLUSIVE
                    && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[tileY * MC_MAP_XY_LIMIT
                           + DAT_TerrainDefinedData::instance.footprintSideOffsets[rotation][0].x + x]
                        != 0
                    && (this->LogicLayer[DAT_ViewportRenderState::instance.translationMatrix[tileY].addXgetTile
                            + DAT_TerrainDefinedData::instance.footprintSideOffsets[rotation][0].x + x]
                           & L_WALL_OR_GATEHOUSE)
                        != 0
                    && (this->LogicLayer[DAT_ViewportRenderState::instance.translationMatrix[tileY].addXgetTile
                            + DAT_TerrainDefinedData::instance.footprintSideOffsets[rotation][0].x + x]
                           & (L_STOCKPILEUnk | L_STAIRS))
                        == 0) {
                    wallTileCount++;
                    *wall = 1;
                }
            }
            {
                int const tileY = DAT_TerrainDefinedData::instance.footprintSideOffsets[rotation][1].y + y;
                if ((uint)(DAT_TerrainDefinedData::instance.footprintSideOffsets[rotation][1].x + x)
                        <= MC_MAP_XY_LIMIT_INCLUSIVE
                    && tileY >= 0 && tileY <= MC_MAP_XY_LIMIT_INCLUSIVE
                    && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[tileY * MC_MAP_XY_LIMIT
                           + DAT_TerrainDefinedData::instance.footprintSideOffsets[rotation][1].x + x]
                        != 0
                    && (this->LogicLayer[DAT_ViewportRenderState::instance.translationMatrix[tileY].addXgetTile
                            + DAT_TerrainDefinedData::instance.footprintSideOffsets[rotation][1].x + x]
                           & L_WALL_OR_GATEHOUSE)
                        != 0
                    && (this->LogicLayer[DAT_ViewportRenderState::instance.translationMatrix[tileY].addXgetTile
                            + DAT_TerrainDefinedData::instance.footprintSideOffsets[rotation][1].x + x]
                           & (L_STOCKPILEUnk | L_STAIRS))
                        == 0) {
                    *wall += 1;
                    wallTileCount++;
                }
            }
            {
                int const tileY = DAT_TerrainDefinedData::instance.footprintSideOffsets[rotation][2].y + y;
                if ((uint)(DAT_TerrainDefinedData::instance.footprintSideOffsets[rotation][2].x + x)
                        <= MC_MAP_XY_LIMIT_INCLUSIVE
                    && tileY >= 0 && tileY <= MC_MAP_XY_LIMIT_INCLUSIVE
                    && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[tileY * MC_MAP_XY_LIMIT
                           + DAT_TerrainDefinedData::instance.footprintSideOffsets[rotation][2].x + x]
                        != 0
                    && (this->LogicLayer[DAT_ViewportRenderState::instance.translationMatrix[tileY].addXgetTile
                            + DAT_TerrainDefinedData::instance.footprintSideOffsets[rotation][2].x + x]
                           & L_WALL_OR_GATEHOUSE)
                        != 0
                    && (this->LogicLayer[DAT_ViewportRenderState::instance.translationMatrix[tileY].addXgetTile
                            + DAT_TerrainDefinedData::instance.footprintSideOffsets[rotation][2].x + x]
                           & (L_STOCKPILEUnk | L_STAIRS))
                        == 0) {
                    *wall += 1;
                    wallTileCount++;
                }
            }
            {
                int const tileY = DAT_TerrainDefinedData::instance.footprintSideOffsets[rotation][3].y + y;
                if ((uint)(DAT_TerrainDefinedData::instance.footprintSideOffsets[rotation][3].x + x)
                        <= MC_MAP_XY_LIMIT_INCLUSIVE
                    && tileY >= 0 && tileY <= MC_MAP_XY_LIMIT_INCLUSIVE
                    && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[tileY * MC_MAP_XY_LIMIT
                           + DAT_TerrainDefinedData::instance.footprintSideOffsets[rotation][3].x + x]
                        != 0
                    && (this->LogicLayer[DAT_ViewportRenderState::instance.translationMatrix[tileY].addXgetTile
                            + DAT_TerrainDefinedData::instance.footprintSideOffsets[rotation][3].x + x]
                           & L_WALL_OR_GATEHOUSE)
                        != 0
                    && (this->LogicLayer[DAT_ViewportRenderState::instance.translationMatrix[tileY].addXgetTile
                            + DAT_TerrainDefinedData::instance.footprintSideOffsets[rotation][3].x + x]
                           & (L_STOCKPILEUnk | L_STAIRS))
                        == 0) {
                    *wall += 1;
                    wallTileCount++;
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
