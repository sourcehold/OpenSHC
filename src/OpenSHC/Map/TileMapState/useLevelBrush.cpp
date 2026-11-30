#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Enums/EditorAffectType.hpp"
#include "OpenSHC/Map/TileMapState/NeighbourFlagsGlobalAsm.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Enums::EAT_LAND;
    using OpenSHC::Map::Enums::EAT_WATER;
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

    // FUNCTION: STRONGHOLDCRUSADER 0x00502110
    void TileMapState::useLevelBrush(int tile, int y, uint brush, int unused)
    {
        int const brushSize = DAT_TerrainDefinedData::instance.BrushSizeArray[brush];
        int highest = 0;
        int lowest = 200;
        int const baseTile = tile;
        int const baseY = y;
        int index;
        for (index = 0; index < brushSize; index++) {
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::getTileForBrush, this)(
                1, index, &tile, &y, baseTile, baseY);
            if ((this->LogicLayer[tile] & (L_BORDER | L_BORDER_EDGE)) == 0) {
                int const height = this->HeightLayer[tile];
                if (height > highest) {
                    highest = height;
                }
                if (height < lowest) {
                    lowest = height;
                }
            }
        }

        int const average = (lowest + highest) / 2;
        tile = baseTile;
        y = baseY;
        for (index = 0; index < brushSize; index++) {
            MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::getTileForBrush, this)(
                1, index, &tile, &y, baseTile, baseY);
            int const brushTile = *(int volatile*)&tile;
            uint const logic = this->LogicLayer[brushTile];
            if ((logic & (L_BORDER | L_BORDER_EDGE)) != 0) {
                continue;
            }
            if ((logic & (L_SEA | L_MARSH)) != 0 && this->editorAffectType == EAT_LAND) {
                continue;
            }
            if ((logic & (L_SEA | L_MARSH)) == 0 && this->editorAffectType == EAT_WATER) {
                continue;
            }
            if ((logic & (L_WALL_OR_GATEHOUSE | L_BUILDING | L_MOAT_DUG_OR_PLANNED | L_KEEP_NON_MANOR_HOUSE | L_MOAT))
                != 0) {
                continue;
            }
            if (this->BuildingLayer[brushTile] != 0 || (logic & L_SEA) != 0) {
                continue;
            }

            if ((logic & L_RIVER) != 0) {
                this->HeightLayer[brushTile] += 8;
            }
            this->LogicLayer[brushTile] &= ~L_ROCKY;
            byte& height = this->HeightLayer[brushTile];
            if (this->HeightLayer[brushTile] < average) {
                height = ((average - height) / 10) + height + 1;
                this->Logic2Layer[brushTile] = 0;
            } else if (this->HeightLayer[brushTile] > average) {
                height = height - ((height - average) / 10) - 1;
                this->Logic2Layer[brushTile] = 0;
            }
            if (this->HeightLayer[brushTile] < 8) {
                this->HeightLayer[brushTile] = 8;
            }
            if (this->HeightLayer[brushTile] > 156) {
                this->HeightLayer[brushTile] = 156;
            }
            this->DefaultHeightLayer[brushTile] = height;
            if ((this->LogicLayer[brushTile] & L_RIVER) != 0) {
                height -= 8;
            }
            int const brushY = *(int volatile*)&y;
            this->DAT_SomeTile = brushTile;
            this->DAT_SomeY = brushY;

            MACRO_MARK_CHANGED_NEIGHBOURS_GLOBAL();
            MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::updatePathLinkagesInAllEightDirections,
                DAT_PathFindingState::ptr)(brushY, brushTile);
        }
    }

}
}
