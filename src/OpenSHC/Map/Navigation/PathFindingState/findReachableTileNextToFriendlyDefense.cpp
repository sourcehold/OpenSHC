#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_ClimbLogicDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004A1830
        // FUNCTION: STRONGHOLDCRUSADER 0x004A16C0
        int PathFindingState::findReachableTileNextToFriendlyDefense(int playerID, uint x, uint y)
        {
            if (MC_MAP_XY_LIMIT_MIN_1 < x || MC_MAP_XY_LIMIT_MIN_1 < y) {
                return 0;
            }
            if (DAT_ViewportRenderState.validTiles[y * MC_MAP_XY_LIMIT + x] == 0) {
                return 0;
            }
            this->calculations += 1;
            this->searchGeneration += 1;
            if (Enums::PFC_SEARCH_GENERATION_LIMIT < this->searchGeneration) {
                this->searchGeneration = 1;
                DAT_LowLevelMemory.fillMemory_ByteValue(
                    sizeof(DAT_TileMapState.WalkLayer), 0, &DAT_TileMapState.WalkLayer[0]);
            }
            this->searchQueue.readIndex = 0;
            this->searchQueue.writeIndex = 1;
            this->searchQueue.currentDistance = 1;
            this->searchQueue.yQueue[0] = y;
            this->searchQueue.xQueue[0] = x;
            this->searchQueue.tilesQueue[0] = DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x;
            DAT_TileMapState.CertainPathLayer[this->searchQueue.tilesQueue[0]] = this->searchQueue.currentDistance;
            DAT_TileMapState.WalkLayer[this->searchQueue.tilesQueue[0]] = this->searchGeneration;
            while (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
                int _candidateTile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (_candidateTile < 0) {
                    return 0;
                }
                if (MC_MAP_TILES_COUNT <= _candidateTile) {
                    return 0;
                }
                int _x = this->searchQueue.xQueue[this->searchQueue.readIndex];
                int _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                this->searchQueue.currentDistance = DAT_TileMapState.CertainPathLayer[_candidateTile];
                if (MC_MAP_TILES_COUNT < this->searchQueue.currentDistance) {
                    return 0;
                }
                byte _link = DAT_TileMapState.PathLinkageLayer[_candidateTile];
                for (int _direction = 0; _direction < Enums::PFC_DIRECTIONS; ++_direction) {
                    int _candidate = DAT_TileMapState.directionTranslationMatrix[_y][_direction] + _candidateTile;
                    if (DAT_TileMapState.WalkLayer[_candidate] != this->searchGeneration
                        && (DAT_TileMapState.LogicLayer[_candidate]
                               & (LogicHelpers::L_BORDER | LogicHelpers::L_BORDER_EDGE))
                            == 0) {
                        if ((DAT_ClimbLogicDefinedData.BitFlagHelperForPathLinkage[_direction] & _link) == 0) {
                            short _building = DAT_TileMapState.BuildingLayer[_candidate];
                            if (_building != 0) {
                                switch (DAT_BuildingsState.buildings[_building].buildingType) {
                                case OpenSHC::Map::Buildings::BT_MERCENARYPOST:
                                case OpenSHC::Map::Buildings::BT_BARRACKS:
                                case OpenSHC::Map::Buildings::BT_MANORHOUSE:
                                case OpenSHC::Map::Buildings::BT_STONEKEEP:
                                case OpenSHC::Map::Buildings::BT_STRONGHOLD:
                                case OpenSHC::Map::Buildings::BT_KEEPFOUR:
                                case OpenSHC::Map::Buildings::BT_KEEPFIVE:
                                case OpenSHC::Map::Buildings::BT_GATEHOUSELARGE:
                                case OpenSHC::Map::Buildings::BT_GATEHOUSESMALL:
                                case OpenSHC::Map::Buildings::BT_TOWER1:
                                case OpenSHC::Map::Buildings::BT_TOWER2:
                                case OpenSHC::Map::Buildings::BT_TOWER3:
                                case OpenSHC::Map::Buildings::BT_TOWER4:
                                case OpenSHC::Map::Buildings::BT_TOWER5:
                                    if (DAT_GameState.mapAndTime
                                            .playerTeams[DAT_BuildingsState.buildings[_building].owner]
                                        == DAT_GameState.mapAndTime.playerTeams[playerID]) {
                                        return _candidateTile;
                                    }
                                }
                            }
                        } else {
                            DAT_TileMapState.CertainPathLayer[_candidate] = this->searchQueue.currentDistance + 1;
                            DAT_TileMapState.WalkLayer[_candidate] = this->searchGeneration;
                            this->searchQueue.xQueue[this->searchQueue.writeIndex]
                                = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].short_.xOffset
                                + _x;
                            this->searchQueue.yQueue[this->searchQueue.writeIndex]
                                = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[_direction].short_.yOffset
                                + _y;
                            this->searchQueue.tilesQueue[this->searchQueue.writeIndex] = _candidate;
                            this->searchQueue.writeIndex += 1;
                            if (MC_MAP_TILES_COUNT <= this->searchQueue.writeIndex) {
                                this->searchQueue.writeIndex = 0;
                            }
                        }
                    }
                }
                this->searchQueue.readIndex += 1;
                if (MC_MAP_TILES_COUNT <= this->searchQueue.readIndex) {
                    this->searchQueue.readIndex = 0;
                }
            }
            return 0;
        }

    }
}
}
