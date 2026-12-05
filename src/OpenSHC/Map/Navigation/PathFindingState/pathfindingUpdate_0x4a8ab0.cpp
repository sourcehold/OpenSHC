#include "../PathFindingState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::DE::SHCDE::eSFX;
        using OpenSHC::Map::Buildings::BT_ARMORY;
        using OpenSHC::Map::Buildings::BT_CAMPGROUND;
        using OpenSHC::Map::Buildings::BT_CATHEDRAL;
        using OpenSHC::Map::Buildings::BT_CHAPEL;
        using OpenSHC::Map::Buildings::BT_CHURCH;
        using OpenSHC::Map::Buildings::BT_GRANARY;
        using OpenSHC::Map::Buildings::BT_KEEPDOOR;
        using OpenSHC::Map::Buildings::BT_KEEPDOOR_LEFT;
        using OpenSHC::Map::Buildings::BT_KEEPDOOR_RIGHT;
        using OpenSHC::Map::Buildings::BT_MANORHOUSE;
        using OpenSHC::Map::Buildings::BT_SIGNPOST;
        using OpenSHC::Map::Buildings::BT_STOCKPILE;
        using OpenSHC::Map::Buildings::BT_STONEKEEP;
        using OpenSHC::Map::Buildings::BT_STRONGHOLD;
        using OpenSHC::Map::Enums::CD_UPPER_LIMIT;
        using OpenSHC::Map::LogicHelpers::L_BORDER;
        using OpenSHC::Map::LogicHelpers::L_BORDER_EDGE;
        using OpenSHC::Map::LogicHelpers::L_CRENEL;
        using OpenSHC::Map::LogicHelpers::L_CRENEL_VARIATIONUnk;
        using OpenSHC::Map::LogicHelpers::L_MOAT;
        using OpenSHC::Map::LogicHelpers::L_MOAT_DUG_OR_PLANNED;
        using OpenSHC::Map::LogicHelpers::L_PLAIN2_AND_PITCH;
        using OpenSHC::Map::LogicHelpers::L_STAIRS;
        using OpenSHC::Map::LogicHelpers::L_STOCKPILEUnk;
        using OpenSHC::Map::LogicHelpers::L_UNKNOWN_WALL_RELATED;
        using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;

        // FUNCTION: STRONGHOLDCRUSADER 0x004A8AB0
        void PathFindingState::pathfindingUpdate_0x4a8ab0(int param_1)
        {
            this->searchGeneration++;
            this->calculations++;
            if (this->searchGeneration > 32000) {
                this->searchGeneration = 1;
                MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                    0x27420, 0, DAT_TileMapState::instance.WalkLayer);
            }
            this->searchQueue.currentDistance = 1;
            this->searchQueue.readIndex = 0;
            this->searchQueue.writeIndex = 1;
            // the tiles that were cleared are collected in the second half of the queue
            int _changed = MC_MAP_TILES_COUNT / 2;
            // seed the search with every signpost
            int _seeds = 0;
            for (int _signpost = 0; _signpost < 8; _signpost++) {
                int const _buildingID = DAT_GameState::instance.mapAndTime.signpostIDs[_signpost];
                if (_buildingID != 0) {
                    int const _x = DAT_BuildingsState::instance.buildings[_buildingID].x;
                    int const _y = DAT_BuildingsState::instance.buildings[_buildingID].y;
                    this->searchQueue.yQueue[_seeds] = (short)_y;
                    this->searchQueue.xQueue[_seeds] = (short)_x;
                    this->searchQueue.tilesQueue[_seeds]
                        = DAT_ViewportRenderState::instance.translationMatrix[_y].addXgetTile + _x;
                    DAT_TileMapState::instance.CertainPathLayer[this->searchQueue.tilesQueue[_seeds]]
                        = (short)this->searchQueue.currentDistance;
                    DAT_TileMapState::instance.WalkLayer[this->searchQueue.tilesQueue[_seeds]]
                        = (short)this->searchGeneration;
                    _seeds++;
                }
            }
            while (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
                uint const _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (_tile > MC_MAP_TILES_COUNT_MIN_1) {
                    break;
                }
                int const _x = this->searchQueue.xQueue[this->searchQueue.readIndex];
                int const _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                this->searchQueue.currentDistance = DAT_TileMapState::instance.CertainPathLayer[_tile];
                if (this->searchQueue.currentDistance > MC_MAP_TILES_COUNT
                    || this->searchQueue.currentDistance > param_1) {
                    break;
                }
                int* _pChangedTile = &this->searchQueue.tilesQueue[_changed];
                short* _pChangedY = &this->searchQueue.yQueue[_changed];
                short* _pChangedX = &this->searchQueue.xQueue[_changed];
                for (int _direction = 0; _direction < CD_UPPER_LIMIT; _direction++) {
                    int const _next = DAT_TileMapState::instance.directionTranslationMatrix[_y][_direction] + _tile;
                    uint const _logic = DAT_TileMapState::instance.LogicLayer[_next];
                    if (DAT_TileMapState::instance.WalkLayer[_next] == this->searchGeneration
                        || (_logic & (L_BORDER | L_BORDER_EDGE)) != 0) {
                        continue;
                    }
                    DAT_TileMapState::instance.CertainPathLayer[_next] = (short)this->searchQueue.currentDistance + 1;
                    DAT_TileMapState::instance.WalkLayer[_next] = (short)this->searchGeneration;
                    this->searchQueue.xQueue[this->searchQueue.writeIndex]
                        = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction].int_.xOffset
                        + _x;
                    this->searchQueue.yQueue[this->searchQueue.writeIndex]
                        = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction].int_.yOffset
                        + _y;
                    this->searchQueue.tilesQueue[this->searchQueue.writeIndex] = _next;
                    // destroy the buildings in the way, except the indestructible ones
                    if (DAT_TileMapState::instance.BuildingLayer[_next] != 0) {
                        int const _buildingID = DAT_TileMapState::instance.BuildingLayer[_next];
                        int const _type = DAT_BuildingsState::instance.buildings[_buildingID].buildingType;
                        switch (_type) {
                        case BT_STOCKPILE:
                        case BT_ARMORY:
                        case BT_GRANARY:
                        case BT_CHAPEL:
                        case BT_CHURCH:
                        case BT_CATHEDRAL:
                        case BT_MANORHOUSE:
                        case BT_STONEKEEP:
                        case BT_STRONGHOLD:
                        case BT_SIGNPOST:
                        case BT_CAMPGROUND:
                        case BT_KEEPDOOR_LEFT:
                        case BT_KEEPDOOR_RIGHT:
                        case BT_KEEPDOOR:
                            break;
                        default:
                            DAT_TileMapState::instance.showNoRubbleWhenDestroyingBuilding
                                = DAT_BuildingDefinedData::instance.BuildingShowRubbleWhenDestroyed[_type] == 0;
                            MACRO_CALL_MEMBER(OpenSHC::Map::Buildings::BuildingsState_Func::destroyBuilding,
                                DAT_BuildingsState::ptr)(_buildingID);
                            MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playSFXAtLocation, DAT_SFXState::ptr)(
                                DAT_BuildingsState::instance.buildings[_buildingID].x,
                                DAT_BuildingsState::instance.buildings[_buildingID].y,
                                OpenSHC::DE::SHCDE::FX_BUILDING_SMASH);
                        }
                    }
                    // remove walls, towers and gatehouses
                    if ((_logic & L_WALL_OR_GATEHOUSE) != 0 && (_logic & L_STOCKPILEUnk) == 0) {
                        MACRO_CALL_MEMBER(OpenSHC::Map::Entities::EntityState_Func::destroyEntitiesOnTile,
                            DAT_EntityState::ptr)(_next);
                        DAT_TileMapState::instance.LogicLayer[_next] &= ~(
                            L_WALL_OR_GATEHOUSE | L_CRENEL | L_STAIRS | L_UNKNOWN_WALL_RELATED | L_CRENEL_VARIATIONUnk);
                        _changed++;
                        DAT_TileMapState::instance.HeightLayer[_next]
                            = DAT_TileMapState::instance.DefaultHeightLayer[_next];
                        DAT_TileMapState::instance.DamageLayer[_next] = 0;
                        DAT_PathFindingState::instance.toggleUpdateSeparateAreaTileMap = 1;
                        DAT_TileMapState::instance.field_0x554a30 = 1;
                        *_pChangedX = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction]
                                          .int_.xOffset
                            + _x;
                        *_pChangedY = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction]
                                          .int_.yOffset
                            + _y;
                        *_pChangedTile = _next;
                        _pChangedY++;
                        _pChangedX++;
                        _pChangedTile++;
                    }
                    // fill the moat
                    if ((_logic & L_MOAT) != 0) {
                        MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::clearMoatDataAtTile, DAT_TileMapState::ptr)(
                            DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction].int_.xOffset
                                + _x,
                            DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction].int_.yOffset
                                + _y);
                        _changed++;
                        DAT_TileMapState::instance.HeightLayer[_next] = 8;
                        DAT_TileMapState::instance.LogicLayer[_next] &= ~(L_MOAT | L_MOAT_DUG_OR_PLANNED);
                        *_pChangedX = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction]
                                          .int_.xOffset
                            + _x;
                        *_pChangedY = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction]
                                          .int_.yOffset
                            + _y;
                        *_pChangedTile = _next;
                        _pChangedX++;
                        _pChangedY++;
                        _pChangedTile++;
                    }
                    if ((_logic & L_PLAIN2_AND_PITCH) != 0) {
                        DAT_TileMapState::instance.LogicLayer[_next] &= ~L_PLAIN2_AND_PITCH;
                    }
                    this->searchQueue.writeIndex++;
                    if (this->searchQueue.writeIndex >= MC_MAP_TILES_COUNT) {
                        this->searchQueue.writeIndex = 0;
                    }
                }
                this->searchQueue.readIndex++;
                if (this->searchQueue.readIndex >= MC_MAP_TILES_COUNT) {
                    this->searchQueue.readIndex = 0;
                }
            }
            // then refresh the linkage and walk layers around every cleared tile
            for (int _index = MC_MAP_TILES_COUNT / 2; _index < _changed; _index++) {
                MACRO_CALL_MEMBER(
                    OpenSHC::Map::Navigation::PathFindingState_Func::updatePathLinkagesInAllEightDirections,
                    DAT_PathFindingState::ptr)(this->searchQueue.yQueue[_index], this->searchQueue.tilesQueue[_index]);
                MACRO_CALL_MEMBER(OpenSHC::Map::Navigation::PathFindingState_Func::updateWalkAndPathLayer,
                    DAT_PathFindingState::ptr)(7, this->searchQueue.xQueue[_index], this->searchQueue.yQueue[_index]);
            }
        }

    }
}
}
