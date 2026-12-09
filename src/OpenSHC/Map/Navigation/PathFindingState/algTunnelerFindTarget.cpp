#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/Location/Point8ShortXY.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/LogicHelpers/WallOwner.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Buildings::BT_TOWER1;
        using OpenSHC::Map::Buildings::BT_TOWER3;
        using OpenSHC::Map::Enums::CD_UPPER_LIMIT;
        using OpenSHC::Map::Location::Point8ShortXY;
        using OpenSHC::Map::LogicHelpers::L_BORDER;
        using OpenSHC::Map::LogicHelpers::L_BORDER_EDGE;
        using OpenSHC::Map::LogicHelpers::L_FORD;
        using OpenSHC::Map::LogicHelpers::L_MOAT;
        using OpenSHC::Map::LogicHelpers::L_RIVER;
        using OpenSHC::Map::LogicHelpers::L_ROCKY;
        using OpenSHC::Map::LogicHelpers::L_SEA;
        using OpenSHC::Map::LogicHelpers::L_STOCKPILEUnk;
        using OpenSHC::Map::LogicHelpers::L_TREE;
        using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;
        using OpenSHC::Map::LogicHelpers::WO_OWNER_MASK;

        // FUNCTION: STRONGHOLDCRUSADER 0x0049B5B0
        void PathFindingState::algTunnelerFindTarget(
            int playerID, int targetPlayerID, int distance, int originX, int originY)
        {
            this->calculations++;
            MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                0x27420, 0, (void*)((int)(DAT_TileMapState::instance.CertainPathLayer)));
            this->ALG_TargetTile = 0;
            this->ALG_TargetY = 0;
            this->ALG_TargetX = 0;
            if ((uint)originX > MC_MAP_XY_LIMIT_INCLUSIVE || (uint)originY > MC_MAP_XY_LIMIT_INCLUSIVE
                || DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[originY * MC_MAP_XY_LIMIT + originX]
                    == 0) {
                return;
            }
            this->searchGeneration++;
            if (this->searchGeneration > 32000) {
                this->searchGeneration = 1;
                MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                    0x27420, 0, (void*)((int)(DAT_TileMapState::instance.WalkLayer)));
            }
            this->searchQueue.readIndex = 0;
            this->searchQueue.writeIndex = 1;
            this->searchQueue.currentDistance = 1;
            this->searchQueue.yQueue[0] = (short)originY;
            this->searchQueue.xQueue[0] = (short)originX;
            this->searchQueue.tilesQueue[0]
                = DAT_ViewportRenderState::instance.translationMatrix[originY].addXgetTile + originX;
            DAT_TileMapState::instance.CertainPathLayer[this->searchQueue.tilesQueue[0]]
                = (short)this->searchQueue.currentDistance;
            DAT_TileMapState::instance.WalkLayer[this->searchQueue.tilesQueue[0]] = (short)this->searchGeneration;
            // Structurally closer (kind 0.970 -> 0.982, delta 8 -> 2) but only 86.6% instead of 89.9%: end the loop
            // body, after the readIndex wrap, with
            //
            //   if (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
            //       continue;
            //   }
            //   return;
            //
            // (break instead of return is identical). The loop is then not rotated, the continue is threaded past the
            // header test to the body, and the latch becomes the original's `cmp; je <epilogue>; mov ebx, 1; jmp body`
            // (the constant reload sits in the single-successor jmp block instead of an airlock before the body, and
            // the duplicated pop/ret epilogue is gone). Left in that form: the body's `mov eax, [readIndex]` reload is
            // CSE'd into the header test (the original's entry test uses ecx and the body reloads into eax, as a
            // rotated while does), which moves the entry registers and schedules `lea ecx, [edi + edi*2]` later.
            while (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
                int _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (_tile < 0) {
                    return;
                }
                if (_tile >= MC_MAP_TILES_COUNT) {
                    return;
                }
                int _x = this->searchQueue.xQueue[this->searchQueue.readIndex];
                int _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                // an enemy wall, tower or gatehouse of the target player (any enemy with
                // targetPlayerID 0)
                if ((DAT_TileMapState::instance.LogicLayer[_tile] & L_WALL_OR_GATEHOUSE) != 0
                    && (DAT_TileMapState::instance.LogicLayer[_tile] & L_STOCKPILEUnk) == 0) {
                    uint const _wallOwner = (DAT_TileMapState::instance.WallOwnerLayer[_tile] & WO_OWNER_MASK) + 1;
                    if ((targetPlayerID == 0 || targetPlayerID == _wallOwner)
                        && DAT_GameState::instance.mapAndTime.playerTeams[playerID]
                            != DAT_GameState::instance.mapAndTime.playerTeams[_wallOwner]) {
                        this->ALG_TargetX = _x;
                        this->ALG_TargetY = _y;
                        this->ALG_TargetTile = _tile;
                        return;
                    }
                }
                // or an enemy building
                short const _buildingTile = DAT_TileMapState::instance.BuildingLayer[_tile];
                if (_buildingTile != 0) {
                    int const _buildingID = _buildingTile;
                    if ((targetPlayerID == 0
                            || targetPlayerID == DAT_BuildingsState::instance.buildings[_buildingID].owner)
                        && DAT_GameState::instance.mapAndTime.playerTeams[playerID]
                            != DAT_GameState::instance.mapAndTime
                                .playerTeams[DAT_BuildingsState::instance.buildings[_buildingID].owner]) {
                        this->ALG_TargetX = _x;
                        this->ALG_TargetY = _y;
                        this->ALG_TargetTile = _tile;
                        return;
                    }
                }
                this->searchQueue.currentDistance = DAT_TileMapState::instance.CertainPathLayer[_tile];
                if (this->searchQueue.currentDistance > distance) {
                    return;
                }
                // tunnel through open ground, empty tiles and towers, but not water, rocks,
                // trees or the moat
                for (int _direction = 0; _direction < CD_UPPER_LIMIT; _direction += 2) {
                    int _next = DAT_TileMapState::instance.directionTranslationMatrix[_y][_direction] + _tile;
                    int _type;
                    uint const _logic = DAT_TileMapState::instance.LogicLayer[_next];
                    if (DAT_TileMapState::instance.WalkLayer[_next] != this->searchGeneration
                        && (_logic & (L_SEA | L_BORDER | L_BORDER_EDGE | L_ROCKY)) == 0
                        && (_logic & (L_TREE | L_RIVER | L_FORD)) == 0
                        && (DAT_TileMapState::instance.BuildingLayer[_next] == 0
                            || (_type = (short)DAT_BuildingsState::instance
                                    .buildings[DAT_TileMapState::instance.BuildingLayer[_next]]
                                    .buildingType,
                                _type >= BT_TOWER1 && _type <= BT_TOWER3))
                        && (_logic & L_MOAT) == 0) {
                        DAT_TileMapState::instance.CertainPathLayer[_next]
                            = (short)this->searchQueue.currentDistance + 1;
                        DAT_TileMapState::instance.WalkLayer[_next] = (short)this->searchGeneration;
                        this->searchQueue.xQueue[this->searchQueue.writeIndex]
                            = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction]
                                  .short_.xOffset
                            + _x;
                        this->searchQueue.yQueue[this->searchQueue.writeIndex]
                            = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction]
                                  .short_.yOffset
                            + _y;
                        this->searchQueue.tilesQueue[this->searchQueue.writeIndex] = _next;
                        this->searchQueue.writeIndex++;
                        if (this->searchQueue.writeIndex >= MC_MAP_TILES_COUNT) {
                            this->searchQueue.writeIndex = 0;
                        }
                    }
                }
                this->searchQueue.readIndex++;
                if (this->searchQueue.readIndex >= MC_MAP_TILES_COUNT) {
                    this->searchQueue.readIndex = 0;
                }
            }
        }

    } // namespace Navigation
} // namespace Map
} // namespace OpenSHC
