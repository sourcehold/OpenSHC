#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/Location/Point8ShortXY.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/LogicHelpers/WallOwner.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Game::GM_SOLITARY;
        using OpenSHC::Map::Buildings::BT_CAMPFIRE;
        using OpenSHC::Map::Buildings::BT_CAMPGROUND;
        using OpenSHC::Map::Buildings::BT_KEEPDOOR;
        using OpenSHC::Map::Buildings::BT_KEEPDOOR_LEFT;
        using OpenSHC::Map::Buildings::BT_KEEPDOOR_RIGHT;
        using OpenSHC::Map::Buildings::BT_KILLINGPIT;
        using OpenSHC::Map::Buildings::BT_MANORHOUSE;
        using OpenSHC::Map::Buildings::BT_PARADEGROUND;
        using OpenSHC::Map::Buildings::BT_PARADEGROUND2;
        using OpenSHC::Map::Buildings::BT_PARADEGROUND3;
        using OpenSHC::Map::Buildings::BT_PARADEGROUND4;
        using OpenSHC::Map::Buildings::BT_PARADEGROUND5;
        using OpenSHC::Map::Buildings::BT_SIGNPOST;
        using OpenSHC::Map::Buildings::BT_STOCKPILE;
        using OpenSHC::Map::Buildings::BT_STONEKEEP;
        using OpenSHC::Map::Buildings::BT_STRONGHOLD;
        using OpenSHC::Map::Enums::CD_UPPER_LIMIT;
        using OpenSHC::Map::LogicHelpers::L_BORDER;
        using OpenSHC::Map::LogicHelpers::L_BORDER_EDGE;
        using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;
        using OpenSHC::Map::LogicHelpers::WO_OWNER_MASK;

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x004A1230
        void PathFindingState::aggressiveStanceTargetBuildingAtRange(int unitID, int maxDistance)
        {
            uint const _unitX = DAT_UnitsState::instance.units[unitID].x;
            uint const _unitY = DAT_UnitsState::instance.units[unitID].y;
            this->calculations++;
            this->ALG_ResultTile = 0;
            this->ALG_ResultY = 0;
            this->ALG_ResultX = 0;
            if (_unitX > MC_MAP_XY_LIMIT_INCLUSIVE || _unitY > MC_MAP_XY_LIMIT_INCLUSIVE) {
                return;
            }
            if (DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[_unitY * MC_MAP_XY_LIMIT + _unitX] == 0) {
                return;
            }
            this->searchGeneration++;
            if (this->searchGeneration > 32000) {
                this->searchGeneration = 1;
                MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                    0x27420, 0, (void*)((int)(DAT_TileMapState::instance.WalkLayer)));
            }
            this->searchQueue.currentDistance = 1;
            this->searchQueue.writeIndex = 1;
            this->searchQueue.readIndex = 0;
            this->searchQueue.yQueue[0] = (short)_unitY;
            this->searchQueue.xQueue[0] = (short)_unitX;
            this->searchQueue.tilesQueue[0]
                = DAT_ViewportRenderState::instance.translationMatrix[_unitY].addXgetTile + _unitX;
            DAT_TileMapState::instance.CertainPathLayer[this->searchQueue.tilesQueue[0]]
                = (short)this->searchQueue.currentDistance;
            DAT_TileMapState::instance.WalkLayer[this->searchQueue.tilesQueue[0]] = (short)this->searchGeneration;
            if ((DAT_TileMapState::instance.LogicLayer[this->searchQueue.tilesQueue[0]] & (L_BORDER | L_BORDER_EDGE))
                != 0) {
                return;
            }
            if (this->searchQueue.readIndex == this->searchQueue.writeIndex) {
                return;
            }
            PathFindingStatePartB* _queue = &this->searchQueue;
            for (;;) {
                int const _tile = _queue->tilesQueue[_queue->readIndex];
                if (_tile < 0) {
                    return;
                }
                if (_tile >= MC_MAP_TILES_COUNT) {
                    return;
                }
                int const _x = _queue->xQueue[_queue->readIndex];
                int const _y = _queue->yQueue[_queue->readIndex];
                _queue->currentDistance = DAT_TileMapState::instance.CertainPathLayer[_tile];
                if (_queue->currentDistance > MC_MAP_TILES_COUNT) {
                    return;
                }
                if (_queue->currentDistance > maxDistance) {
                    return;
                }
                for (int _direction = 0; _direction < CD_UPPER_LIMIT; _direction += 2) {
                    int const _next = DAT_TileMapState::instance.directionTranslationMatrix[_y][_direction] + _tile;
                    uint const _logic = DAT_TileMapState::instance.LogicLayer[_next];
                    if (DAT_TileMapState::instance.WalkLayer[_next] == this->searchGeneration) {
                        continue;
                    }
                    short const _buildingID = DAT_TileMapState::instance.BuildingLayer[_next];
                    if (_buildingID != 0) {
                        // an enemy building that can be damaged
                        if (DAT_GameState::instance.mapAndTime.playerTeams[DAT_UnitsState::instance.units[unitID].owner]
                            != DAT_GameState::instance.mapAndTime
                                .playerTeams[DAT_BuildingsState::instance.buildings[_buildingID].owner]) {
                            switch (DAT_BuildingsState::instance.buildings[_buildingID].buildingType) {
                            case BT_STOCKPILE:
                            case BT_MANORHOUSE:
                            case BT_STONEKEEP:
                            case BT_STRONGHOLD:
                            case BT_CAMPFIRE:
                            case BT_SIGNPOST:
                            case BT_PARADEGROUND:
                            case BT_CAMPGROUND:
                            case BT_PARADEGROUND2:
                            case BT_PARADEGROUND3:
                            case BT_PARADEGROUND4:
                            case BT_PARADEGROUND5:
                            case BT_KILLINGPIT:
                            case BT_KEEPDOOR_LEFT:
                            case BT_KEEPDOOR_RIGHT:
                            case BT_KEEPDOOR:
                                break;
                            default:
                                if (MACRO_CALL_MEMBER(
                                        OpenSHC::Map::Buildings::BuildingsState_Func::getBuildingHasHealthProperty,
                                        DAT_BuildingsState::ptr)(_buildingID, _next)
                                    != FALSE) {
                                    this->ALG_ResultTile = _next;
                                    return;
                                }
                            }
                        }
                    } else if ((_logic & L_WALL_OR_GATEHOUSE) != 0
                        && (DAT_GameSynchronyState::instance.currentGameMode == GM_SOLITARY
                            || DAT_GameState::instance.mapAndTime.skirmishStrongWalls == 0)
                        && DAT_GameState::instance.mapAndTime
                                .playerTeams[(DAT_TileMapState::instance.WallOwnerLayer[_next] & WO_OWNER_MASK) + 1]
                            != DAT_GameState::instance.mapAndTime
                                .playerTeams[DAT_UnitsState::instance.units[unitID].owner]) {
                        // an enemy wall, unless skirmish walls are strong; WallOwnerLayer holds the player, not the
                        // team
                        this->ALG_ResultTile = _next;
                        return;
                    }
                    if ((_logic & (L_BORDER | L_BORDER_EDGE)) == 0) {
                        DAT_TileMapState::instance.CertainPathLayer[_next] = (short)_queue->currentDistance + 1;
                        DAT_TileMapState::instance.WalkLayer[_next] = (short)this->searchGeneration;
                        _queue->xQueue[_queue->writeIndex]
                            = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction]
                                  .short_.xOffset
                            + _x;
                        _queue->yQueue[_queue->writeIndex]
                            = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction]
                                  .short_.yOffset
                            + _y;
                        _queue->tilesQueue[_queue->writeIndex] = _next;
                        _queue->writeIndex++;
                        if (_queue->writeIndex >= MC_MAP_TILES_COUNT) {
                            _queue->writeIndex = 0;
                        }
                    }
                }
                _queue->readIndex++;
                if (_queue->readIndex >= MC_MAP_TILES_COUNT) {
                    _queue->readIndex = 0;
                }
                if (_queue->readIndex != _queue->writeIndex) {
                    continue;
                }
                return;
            }
        }

    }
}
}
