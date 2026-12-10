#include "../TileMapState.func.hpp"

#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/Enums/MapOrientation.hpp"
#include "OpenSHC/Map/LogicHelpers/RiverFall.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Enums::CD_EAST;
    using OpenSHC::Map::Enums::CD_NORTH;
    using OpenSHC::Map::Enums::CD_SOUTH;
    using OpenSHC::Map::Enums::CD_UPPER_LIMIT;
    using OpenSHC::Map::Enums::CD_WEST;
    using OpenSHC::Map::LogicHelpers::L2_BEACH;
    using OpenSHC::Map::LogicHelpers::L2_OASIS_GRASS;
    using OpenSHC::Map::LogicHelpers::L2_PLATEAU_HIGH;
    using OpenSHC::Map::LogicHelpers::L2_STONES_OR_DRIVEN_SANDUnk;
    using OpenSHC::Map::LogicHelpers::L2_THICK_SCRUB;
    using OpenSHC::Map::LogicHelpers::L_RIVER;
    using OpenSHC::Map::LogicHelpers::RF_EAST_SIDE;
    using OpenSHC::Map::LogicHelpers::RF_SOUTH_AND_EAST_SIDES;
    using OpenSHC::Map::LogicHelpers::RF_SOUTH_SIDE;

    // FUNCTION: STRONGHOLDCRUSADER 0x004FC0B0
    void TileMapState::computeTileCliffEdgeFlags(int tile, int x, int y)
    {
        int const height = this->HeightLayer[tile];
        int lowest = height;
        int highest = height;
        if (DAT_GameSynchronyState::instance.currentGameMode == OpenSHC::Game::GM_MULTIPLAYER) {
            return;
        }

        int heights[CD_UPPER_LIMIT];
        for (int i = 0; i < countof(DAT_TerrainDefinedData::instance.field_0x372c); i++) {
            XYPair offset;
            offset.x = DAT_TerrainDefinedData::instance.field_0x372c[i].x;
            offset.y = DAT_TerrainDefinedData::instance.field_0x372c[i].y;
            uint const neighbourY = offset.y + y;
            uint const neighbourX = offset.x + x;
            heights[i] = height;
            if (neighbourX > MC_MAP_XY_LIMIT_INCLUSIVE || neighbourY > MC_MAP_XY_LIMIT_INCLUSIVE
                || DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[neighbourY * MC_MAP_XY_LIMIT + neighbourX]
                    == 0) {
                continue;
            }
            int const neighbour
                = DAT_ViewportRenderState::instance.translationMatrix[neighbourY].addXgetTile + offset.x + x;
            if ((this->LogicLayer[neighbour] & L_RIVER) == 0) {
                continue;
            }
            heights[i] = this->HeightLayer[neighbour];
            if (heights[i] < lowest) {
                lowest = heights[i];
            } else if (heights[i] > highest) {
                highest = heights[i];
            }
        }

        this->Logic2Layer[tile] &= (L2_BEACH | L2_OASIS_GRASS | L2_PLATEAU_HIGH);
        byte const flags = this->Logic2Layer[tile];
        if (lowest < height) {
            if (this->mapOrientation == OpenSHC::Map::Enums::MO_NORTH) {
                if (heights[CD_EAST] < height && heights[CD_SOUTH] < height) {
                    this->Logic2Layer[tile] = flags | RF_SOUTH_AND_EAST_SIDES;
                } else if (heights[CD_SOUTH] < height) {
                    this->Logic2Layer[tile] = flags | RF_SOUTH_SIDE;
                } else if (heights[CD_EAST] < height) {
                    this->Logic2Layer[tile] = flags | RF_EAST_SIDE;
                }
            } else if (this->mapOrientation == OpenSHC::Map::Enums::MO_SOUTH) {
                if (heights[CD_NORTH] < height && heights[CD_WEST] < height) {
                    this->Logic2Layer[tile] = flags | RF_SOUTH_AND_EAST_SIDES;
                } else if (heights[CD_NORTH] < height) {
                    this->Logic2Layer[tile] = flags | RF_SOUTH_SIDE;
                } else if (heights[CD_WEST] < height) {
                    this->Logic2Layer[tile] = flags | RF_EAST_SIDE;
                }
            } else if (this->mapOrientation == OpenSHC::Map::Enums::MO_EAST) {
                if (heights[CD_SOUTH] < height && heights[CD_WEST] < height) {
                    this->Logic2Layer[tile] = flags | RF_SOUTH_AND_EAST_SIDES;
                } else if (heights[CD_WEST] < height) {
                    this->Logic2Layer[tile] = flags | RF_SOUTH_SIDE;
                } else if (heights[CD_SOUTH] < height) {
                    this->Logic2Layer[tile] = flags | RF_EAST_SIDE;
                }
            } else if (this->mapOrientation == OpenSHC::Map::Enums::MO_WEST) {
                if (heights[CD_NORTH] < height && heights[CD_EAST] < height) {
                    this->Logic2Layer[tile] = flags | RF_SOUTH_AND_EAST_SIDES;
                } else if (heights[CD_EAST] < height) {
                    this->Logic2Layer[tile] = flags | RF_SOUTH_SIDE;
                } else if (heights[CD_NORTH] < height) {
                    this->Logic2Layer[tile] = flags | RF_EAST_SIDE;
                }
            }
        } else if (highest > height) {
            if (highest > height + 16) {
                this->Logic2Layer[tile] = flags | L2_STONES_OR_DRIVEN_SANDUnk;
            } else {
                this->Logic2Layer[tile] = flags | L2_THICK_SCRUB;
            }
        }
    }

}
}
