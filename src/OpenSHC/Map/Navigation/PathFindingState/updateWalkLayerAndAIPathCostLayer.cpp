#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADER 0x004A7090
        void PathFindingState::updateWalkLayerAndAIPathCostLayer(
            int limit, uint borderDistance, dword fromArea, int playerID)
        {
            ++this->searchGeneration;
            if (Enums::PFC_SEARCH_GENERATION_LIMIT < this->searchGeneration) {
                this->searchGeneration = 1;
                MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                    sizeof(DAT_TileMapState::instance.WalkLayer), 0, &DAT_TileMapState::instance.WalkLayer[0]);
            }
            this->searchQueue.currentDistance = 1;
            this->searchQueue.readIndex = 0;
            this->searchQueue.writeIndex = 0;
            this->distance = 0;
            for (int _tile = 0; _tile < MC_MAP_TILES_COUNT; ++_tile) {
                if (DAT_TileMapState::instance.AIZoneLayer[_tile] == 1) {
                    this->searchQueue.yQueue[this->searchQueue.writeIndex]
                        = DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[_tile];
                    this->searchQueue.tilesQueue[this->searchQueue.writeIndex] = _tile;
                    // the next two stores read the tile back from the queue, as the original does
                    DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[DAT_TroopValueState::instance.attackInfo
                            .playerInfo[playerID - 1]
                            .currentPlayerID_OR_attackedPlayerID_OR_one][this->searchQueue
                            .tilesQueue[this->searchQueue.writeIndex]] = this->searchQueue.currentDistance;
                    DAT_TileMapState::instance.WalkLayer[this->searchQueue.tilesQueue[this->searchQueue.writeIndex]]
                        = this->searchGeneration;
                    ++this->searchQueue.writeIndex;
                    if (MC_MAP_TILES_COUNT <= this->searchQueue.writeIndex) {
                        this->searchQueue.writeIndex = 0;
                    }
                }
            }
            // a while: the read index steps and wraps at the end of the body
            for (; this->searchQueue.readIndex != this->searchQueue.writeIndex;) {
                int const _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (_tile < 0) {
                    return;
                }
                if (_tile >= MC_MAP_TILES_COUNT) {
                    return;
                }
                int const _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                this->searchQueue.currentDistance
                    = DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[DAT_TroopValueState::instance.attackInfo
                            .playerInfo[playerID - 1]
                            .currentPlayerID_OR_attackedPlayerID_OR_one][_tile];
                if (this->searchQueue.currentDistance > this->distance) {
                    this->distance = this->searchQueue.currentDistance;
                }
                if (this->searchQueue.currentDistance > limit) {
                    return;
                }
                if (borderDistance != 0 && this->searchQueue.currentDistance == borderDistance
                    && MACRO_CALL_MEMBER(
                        OpenSHC::Map::Navigation::PathFindingState_Func::calculateCanPlayerUnitsNavigateToAreaFromArea,
                        DAT_PathFindingState::ptr)(
                        playerID, fromArea, DAT_TileMapState::instance.PathConnectionLayer[_tile], 0)
                    && DAT_AICState::instance.aiBorderTilesIndex < countof(DAT_AICState::instance.aiBorderTiles)) {
                    DAT_AICState::instance.aiBorderTiles[DAT_AICState::instance.aiBorderTilesIndex].tile = _tile;
                    ++DAT_AICState::instance.aiBorderTilesIndex;
                }
                if ((DAT_TileMapState::instance.LogicLayer[_tile]
                        & (LogicHelpers::L_SEA | LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE
                            | LogicHelpers::L_RIVER))
                    == 0) {
                    // north, east, south and west: the diagonals are not searched
                    for (int _direction = MC_MAP_NORTH; _direction < Enums::PFC_DIRECTIONS; _direction += 2) {
                        int const _candidate
                            = DAT_TileMapState::instance.directionTranslationMatrix[_y][_direction] + _tile;
                        if (DAT_TileMapState::instance.WalkLayer[_candidate] != this->searchGeneration) {
                            DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[DAT_TroopValueState::instance
                                    .attackInfo.playerInfo[playerID - 1]
                                    .currentPlayerID_OR_attackedPlayerID_OR_one][_candidate]
                                = this->searchQueue.currentDistance + 1;
                            DAT_TileMapState::instance.WalkLayer[_candidate] = this->searchGeneration;
                            this->searchQueue.yQueue[this->searchQueue.writeIndex]
                                = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction]
                                      .short_.yOffset
                                + _y;
                            this->searchQueue.tilesQueue[this->searchQueue.writeIndex] = _candidate;
                            ++this->searchQueue.writeIndex;
                            if (MC_MAP_TILES_COUNT <= this->searchQueue.writeIndex) {
                                this->searchQueue.writeIndex = 0;
                            }
                        }
                    }
                }
                ++this->searchQueue.readIndex;
                if (MC_MAP_TILES_COUNT <= this->searchQueue.readIndex) {
                    this->searchQueue.readIndex = 0;
                }
            }
        }

    }
}
}
