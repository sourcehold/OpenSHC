#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_BORDER;
    using OpenSHC::Map::LogicHelpers::L_BORDER_EDGE;
    using OpenSHC::Map::LogicHelpers::L_BUILDING;
    using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
    using OpenSHC::Map::LogicHelpers::L_MARSH;
    using OpenSHC::Map::LogicHelpers::L_MOAT;
    using OpenSHC::Map::LogicHelpers::L_MOAT_DUG_OR_PLANNED;
    using OpenSHC::Map::LogicHelpers::L_RIVER;
    using OpenSHC::Map::LogicHelpers::L_ROCKY;
    using OpenSHC::Map::LogicHelpers::L_SEA;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00502110
    // FUNCTION: STRONGHOLDCRUSADER 0x00501D90
    void TileMapState::raiseLand(int tile, int y, uint brush, int change)
    {
        int const baseTile = tile;
        int const brushSize = DAT_TerrainDefinedData.BrushSizeArray[brush];
        int const baseY = y;
        for (int index = 0; index < brushSize; index++) {
            this->getTileForBrush(TRUE, index, &tile, &y, baseTile, baseY);
            uint const logic = this->LogicLayer[tile];
            if ((logic & (L_BORDER | L_BORDER_EDGE)) != 0) {
                continue;
            }
            if ((logic & (L_SEA | L_MARSH)) != 0 && this->editorAffectType == 0) {
                continue;
            }
            if ((logic & (L_SEA | L_MARSH)) == 0 && this->editorAffectType == 1) {
                continue;
            }
            if ((logic & (L_WALL_OR_GATEHOUSE | L_BUILDING | L_MOAT_DUG_OR_PLANNED | L_KEEP_NON_MANOR_HOUSE | L_MOAT))
                != 0) {
                continue;
            }
            if (this->BuildingLayer[tile] != 0) {
                continue;
            }
            int minHeight;
            int maxHeight;
            if ((logic & L_SEA) != 0) {
                minHeight = 0;
                maxHeight = 0;
            } else if ((logic & (L_SEA | L_MARSH | L_MOAT)) != 0) {
                minHeight = 0;
                maxHeight = 20;
            } else {
                minHeight = 8;
                maxHeight = 128;
            }
            this->LogicLayer[tile] &= ~L_ROCKY;
            if ((this->LogicLayer[tile] & L_RIVER) != 0) {
                this->HeightLayer[tile] += 8;
            }
            this->ChangedLayer[tile] = 2;
            if (this->HeightLayer[tile] <= minHeight) {
                this->HeightLayer[tile] = minHeight;
            }
            if (this->HeightLayer[tile] > 0 || change >= 0) {
                this->HeightLayer[tile] += change;
                this->Logic2Layer[tile] = 0;
            }
            if (this->HeightLayer[tile] < minHeight) {
                this->HeightLayer[tile] = minHeight;
            }
            if (this->HeightLayer[tile] > maxHeight) {
                this->HeightLayer[tile] = maxHeight;
            }
            this->DefaultHeightLayer[tile] = this->HeightLayer[tile];
            if ((this->LogicLayer[tile] & L_RIVER) != 0) {
                this->HeightLayer[tile] -= 8;
            }
            DAT_PathFindingState.updatePathLinkagesInAllEightDirections(y, tile);
        }
        this->forceUpdateTextureTilemap = 1;
        this->forceUpdateLogicalAndMiscDisplayLayers = 1;
    }

}
}
