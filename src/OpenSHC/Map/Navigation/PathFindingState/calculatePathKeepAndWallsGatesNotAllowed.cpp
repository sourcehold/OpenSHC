#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_ClimbLogicDefinedData.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADER 0x00498A40
        BOOLEnum PathFindingState::calculatePathKeepAndWallsGatesNotAllowed(
            int x1, int y1, int x2, int y2, int maxTries)
        {
            bool const onMap = x1 >= 0 && x1 <= MC_MAP_XY_LIMIT_MIN_1 && y1 >= 0 && y1 <= MC_MAP_XY_LIMIT_MIN_1
                && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y1 * MC_MAP_XY_LIMIT + x1] != 0;
            if (!onMap) {
                return FALSE;
            }
            if (x2 != -1) {
                bool const targetOnMap = x2 >= 0 && x2 <= MC_MAP_XY_LIMIT_MIN_1 && y2 >= 0
                    && y2 <= MC_MAP_XY_LIMIT_MIN_1
                    && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y2 * MC_MAP_XY_LIMIT + x2] != 0;
                if (!targetOnMap) {
                    return FALSE;
                }
            }
            ++this->searchGeneration;
            if (Enums::PFC_SEARCH_GENERATION_LIMIT < this->searchGeneration) {
                this->searchGeneration = 1;
                MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                    sizeof(DAT_TileMapState::instance.WalkLayer), 0, &DAT_TileMapState::instance.WalkLayer[0]);
            }
            this->searchQueue.writeIndex = 1;
            this->searchQueue.readIndex = 0;
            this->searchQueue.currentDistance = 1;
            this->searchQueue.yQueue[0] = y1;
            this->searchQueue.xQueue[0] = x1;
            this->searchQueue.tilesQueue[0] = DAT_ViewportRenderState::instance.translationMatrix[y1].addXgetTile + x1;
            // the distance read back from the field, as the original does: a plain 1 reads lower
            DAT_TileMapState::instance.CertainPathLayer[this->searchQueue.tilesQueue[0]]
                = this->searchQueue.currentDistance;
            DAT_TileMapState::instance.WalkLayer[this->searchQueue.tilesQueue[0]] = this->searchGeneration;
            // assigned in each arm: a default of 0 and one if reads lower
            uint _targetTile;
            if (x2 == -1) {
                _targetTile = 0;
            } else {
                _targetTile = DAT_ViewportRenderState::instance.translationMatrix[y2].addXgetTile + x2;
            }
            // a while: the read index steps and wraps at the end of the body
            for (; this->searchQueue.readIndex != this->searchQueue.writeIndex;) {
                uint const _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (_tile == _targetTile) {
                    return TRUE;
                }
                if (this->searchQueue.readIndex >= maxTries) {
                    return FALSE;
                }
                // one unsigned test for both bounds, as the original has it
                if (_tile > MC_MAP_TILES_COUNT_MIN_1) {
                    return FALSE;
                }
                int const _x = this->searchQueue.xQueue[this->searchQueue.readIndex];
                int const _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                this->searchQueue.currentDistance = DAT_TileMapState::instance.CertainPathLayer[_tile];
                for (int _direction = 0; _direction < Enums::PFC_DIRECTIONS; ++_direction) {
                    int const _candidate
                        = DAT_TileMapState::instance.directionTranslationMatrix[_y][_direction] + _tile;
                    if (DAT_TileMapState::instance.WalkLayer[_candidate] == this->searchGeneration) {
                        continue;
                    }
                    if ((DAT_TileMapState::instance.PathLinkageLayer[_tile]
                            & DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[_direction])
                        == 0) {
                        continue;
                    }
                    // a wall, gatehouse or keep tile only through a gatehouse
                    if ((DAT_TileMapState::instance.LogicLayer[_candidate] & LogicHelpers::L_STOCKPILEUnk) == 0
                        && (DAT_TileMapState::instance.LogicLayer[_candidate]
                               & (LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_KEEP_NON_MANOR_HOUSE))
                            != 0) {
                        int const _candidateBuilding = DAT_TileMapState::instance.BuildingLayer[_candidate];
                        if (_candidateBuilding == 0
                            || !DAT_BuildingDefinedData::instance.BuildingIsGateHouseArray
                                [DAT_BuildingsState::instance.buildings[_candidateBuilding].buildingType]) {
                            continue;
                        }
                    }
                    DAT_TileMapState::instance.CertainPathLayer[_candidate] = this->searchQueue.currentDistance + 1;
                    DAT_TileMapState::instance.WalkLayer[_candidate] = this->searchGeneration;
                    this->searchQueue.xQueue[this->searchQueue.writeIndex]
                        = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction].short_.xOffset
                        + _x;
                    this->searchQueue.yQueue[this->searchQueue.writeIndex]
                        = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction].short_.yOffset
                        + _y;
                    this->searchQueue.tilesQueue[this->searchQueue.writeIndex] = _candidate;
                    ++this->searchQueue.writeIndex;
                    if (MC_MAP_TILES_COUNT <= this->searchQueue.writeIndex) {
                        this->searchQueue.writeIndex = 0;
                    }
                }
                ++this->searchQueue.readIndex;
                if (MC_MAP_TILES_COUNT <= this->searchQueue.readIndex) {
                    this->searchQueue.readIndex = 0;
                }
            }
            return FALSE;
        }

    }
}
}
