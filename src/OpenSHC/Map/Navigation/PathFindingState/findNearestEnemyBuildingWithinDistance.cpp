#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalStateShort.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Buildings::BLS_NONE;
        using OpenSHC::Map::Buildings::BLS_REMOVE;
        using OpenSHC::Map::Enums::CD_UPPER_LIMIT;
        using OpenSHC::Map::LogicHelpers::L_BORDER;
        using OpenSHC::Map::LogicHelpers::L_BORDER_EDGE;

        using OpenSHC::Map::Buildings::BuildingLogicalStateShort;

        /*
          BFS from (startX, startY) up to distance maxDistance, checking each visited tile's BuildingLayer.   Returns
          the building ID of the first reachable enemy building (different team to playerID) that is   alive
          (logicalState != 0 and != 3), not on fire, and has a valid fire-related building parameter.   Returns 0 if
          none found. renamed by: Claude Sonnet 4.6
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x004A0460
        int PathFindingState::findNearestEnemyBuildingWithinDistance(
            int playerID, int startX, int startY, int maxDistance)
        {
            this->searchGeneration++;
            this->calculations++;
            if (this->searchGeneration > Enums::PFC_SEARCH_GENERATION_LIMIT) {
                this->searchGeneration = 1;
                MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                    sizeof(DAT_TileMapState::instance.WalkLayer), 0, DAT_TileMapState::instance.WalkLayer);
            }
            this->searchQueue.yQueue[0] = (short)startY;
            this->searchQueue.readIndex = 0;
            this->searchQueue.writeIndex = 1;
            this->searchQueue.currentDistance = 1;
            this->searchQueue.tilesQueue[0]
                = DAT_ViewportRenderState::instance.translationMatrix[startY].addXgetTile + startX;
            DAT_TileMapState::instance.CertainPathLayer[this->searchQueue.tilesQueue[0]]
                = (short)this->searchQueue.currentDistance;
            DAT_TileMapState::instance.WalkLayer[this->searchQueue.tilesQueue[0]] = (short)this->searchGeneration;
            for (; this->searchQueue.readIndex != this->searchQueue.writeIndex;) {
                int _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (_tile < 0) {
                    return 0;
                }
                if (_tile >= MC_MAP_TILES_COUNT) {
                    return 0;
                }
                int _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                this->searchQueue.currentDistance = DAT_TileMapState::instance.CertainPathLayer[_tile];
                if (this->searchQueue.currentDistance > MC_MAP_TILES_COUNT) {
                    return 0;
                }
                if (this->searchQueue.currentDistance > maxDistance) {
                    return 0;
                }
                for (int _direction = 0; _direction < CD_UPPER_LIMIT; _direction++) {
                    int _next = DAT_TileMapState::instance.directionTranslationMatrix[_y][_direction] + _tile;
                    if ((DAT_TileMapState::instance.LogicLayer[_next] & (L_BORDER | L_BORDER_EDGE)) != 0
                        || DAT_TileMapState::instance.WalkLayer[_next] == this->searchGeneration) {
                        continue;
                    }
                    DAT_TileMapState::instance.CertainPathLayer[_next] = (short)this->searchQueue.currentDistance + 1;
                    DAT_TileMapState::instance.WalkLayer[_next] = (short)this->searchGeneration;
                    this->searchQueue.yQueue[this->searchQueue.writeIndex]
                        = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[_direction].short_.yOffset
                        + _y;
                    this->searchQueue.tilesQueue[this->searchQueue.writeIndex] = _next;
                    this->searchQueue.writeIndex++;
                    if (this->searchQueue.writeIndex >= MC_MAP_TILES_COUNT) {
                        this->searchQueue.writeIndex = 0;
                    }
                    int const _buildingID = DAT_TileMapState::instance.BuildingLayer[_next];
                    // an enemy building that stands, is not burning and can catch fire; the building test is an if of
                    // its own because joined with && it changes the register use of the loop
                    if (_buildingID != 0) {
                        if (DAT_GameState::instance.mapAndTime.playerTeams[playerID]
                                != DAT_GameState::instance.mapAndTime
                                    .playerTeams[DAT_BuildingsState::instance.buildings[_buildingID].owner]
                            && DAT_BuildingsState::instance.buildings[_buildingID].logicalState != BLS_NONE
                            && DAT_BuildingsState::instance.buildings[_buildingID].logicalState != BLS_REMOVE
                            && DAT_BuildingsState::instance.buildings[_buildingID].fireDuration == 0) {
                            int const _flammability = MACRO_CALL_MEMBER(
                                OpenSHC::Map::Buildings::BuildingsState_Func::getBuildingFlammabilityFactor,
                                DAT_BuildingsState::ptr)(_buildingID);
                            if (_flammability != 0 && _flammability != 4) {
                                return _buildingID;
                            }
                        }
                    }
                }
                this->searchQueue.readIndex++;
                if (this->searchQueue.readIndex >= MC_MAP_TILES_COUNT) {
                    this->searchQueue.readIndex = 0;
                }
            }
            return 0;
        }

    }
}
}
