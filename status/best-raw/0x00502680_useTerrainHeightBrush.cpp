// Best raw score kept for SHC_3BB0A8C1_0x00502680 useTerrainHeightBrush: 76.4% (reccmp, build of bd2a5b215e),
// source as of d4d9ea5b62 (src/OpenSHC/Map/TileMapState/useTerrainHeightBrush.cpp). Replaced in the commit that added
// this file by the zero-test-first scale ratio (raw 76.2, kind 0.770 -> 0.638, delta 7 -> 4). Not built: see
// status/best-raw/README.md.

#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Enums/TerrainHeightBrushMode.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic2.hpp"
#include "OpenSHC/Map/TileMapState/NeighbourFlagsGlobalAsm.hpp"

#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Enums::THBM_FLAT;
    using OpenSHC::Map::Enums::THBM_MAXIMUM;
    using OpenSHC::Map::Enums::THBM_MINIMUM;
    using OpenSHC::Map::Enums::THBM_SCALE;
    using OpenSHC::Map::LogicHelpers::L2_PLATEAU_HIGH;
    using OpenSHC::Map::LogicHelpers::L2_PLATEAU_MEDIUM;
    using OpenSHC::Map::LogicHelpers::L_BORDER;
    using OpenSHC::Map::LogicHelpers::L_BORDER_EDGE;
    using OpenSHC::Map::LogicHelpers::L_BUILDING;
    using OpenSHC::Map::LogicHelpers::L_DEFAULT_EARTH_OR_TEXTURE;
    using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
    using OpenSHC::Map::LogicHelpers::L_MARSH;
    using OpenSHC::Map::LogicHelpers::L_MOAT;
    using OpenSHC::Map::LogicHelpers::L_RIVER;
    using OpenSHC::Map::LogicHelpers::L_ROCKY;
    using OpenSHC::Map::LogicHelpers::L_SEA;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;

    // FUNCTION: STRONGHOLDCRUSADER 0x00502680
    void TileMapState::useTerrainHeightBrush(int tile, int y, uint brush, TerrainHeightBrushModeShort mode)
    {
        int const baseTile = tile;
        int const baseY = y;
        int const brushSize = DAT_TerrainDefinedData.BrushSizeArray[brush];

        int highest = 0;
        int lowest = 200;
        for (int index = 0; index < brushSize; index++) {
            this->getTileForBrush(1, index, &tile, &y, baseTile, baseY);
            if ((this->LogicLayer[tile] & (L_BORDER | L_BORDER_EDGE)) != 0) {
                continue;
            }
            if (this->HeightLayer[tile] > highest) {
                highest = this->HeightLayer[tile];
            }
            if (this->HeightLayer[tile] < lowest) {
                lowest = this->HeightLayer[tile];
            }
        }

        int const average = (lowest + highest) / 2;
        tile = baseTile;
        y = baseY;
        for (int index = 0; index < brushSize; index++) {
            this->getTileForBrush(1, index, &tile, &y, baseTile, baseY);
            int const brushTile = tile;
            if ((this->LogicLayer[brushTile] & (L_BORDER | L_BORDER_EDGE)) != 0) {
                continue;
            }
            if ((this->LogicLayer[brushTile]
                    & (L_SEA | L_WALL_OR_GATEHOUSE | L_BUILDING | L_KEEP_NON_MANOR_HOUSE | L_MARSH | L_MOAT))
                != 0) {
                continue;
            }
            if (this->BuildingLayer[brushTile] != 0) {
                continue;
            }

            this->HeightLayer[brushTile] += 1;
            byte& height = this->HeightLayer[brushTile];
            if (mode == THBM_MINIMUM) {
                height = 8;
                this->Logic2Layer[brushTile] &= ~(L2_PLATEAU_MEDIUM | L2_PLATEAU_HIGH);
            } else if (mode == THBM_MAXIMUM) {
                height = 156;
                this->LogicLayer[brushTile] |= L_DEFAULT_EARTH_OR_TEXTURE;
            } else if (mode == THBM_FLAT) {
                height = 100;
            } else if (mode == THBM_SCALE) {
                int ratio = 100;
                if (average != 0) {
                    ratio = height * 100 / average;
                }
                ratio = (ratio / 8 + 100) * height / 100;
                if (ratio > 156) {
                    ratio = 156;
                }
                height = ratio;
            }

            if ((this->LogicLayer[brushTile] & L_ROCKY) != 0) {
                int const organism = this->OrganismLayer[brushTile];
                if (organism >= 2000) {
                    DAT_LandscapeState.removeRock(organism - 2000);
                }
            }
            this->LogicLayer[brushTile] &= ~L_ROCKY;
            if (this->HeightLayer[brushTile] < 8) {
                this->HeightLayer[brushTile] = 8;
            }
            if (this->HeightLayer[brushTile] > 156) {
                this->HeightLayer[brushTile] = 156;
            }
            this->DefaultHeightLayer[brushTile] = height;
            if ((this->LogicLayer[brushTile] & L_RIVER) != 0) {
                this->HeightLayer[brushTile] -= 8;
            }
            int const brushY = y;
            this->scanTile = brushTile;
            this->scanTileY = brushY;

            MACRO_MARK_CHANGED_NEIGHBOURS_GLOBAL();
            DAT_PathFindingState.updatePathLinkagesInAllEightDirections(brushY, brushTile);
        }
        this->forceUpdateLogicalAndMiscDisplayLayers = 1;
    }

}
}
