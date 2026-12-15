#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitLogicStateShort.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Enums::CD_UPPER_LIMIT;
        using OpenSHC::Map::LogicHelpers::L_BORDER;
        using OpenSHC::Map::LogicHelpers::L_BORDER_EDGE;
        using OpenSHC::Map::Units::ULS_INVISIBLE;
        using OpenSHC::Map::Units::ULS_REMOVE;

        /*
          Structurally identical to findNearestEnemyBuildingWithinDistance but checks UnitLayer instead of
          BuildingLayer. BFS from (startX, startY) up to distance maxDistance, returns the unit ID of the   first
          reachable live enemy unit (different team to playerID) that is not invisible, not flagged   for removal, and
          not dying. Returns 0 if none found.      renamed by: Claude Sonnet 4.6
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x004A06B0
        int PathFindingState::findNearestEnemyUnitWithinDistance(int playerID, int startX, int startY, int maxDistance)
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
                int const _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if (_tile < 0) {
                    return 0;
                }
                if (_tile >= MC_MAP_TILES_COUNT) {
                    return 0;
                }
                int const _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                this->searchQueue.currentDistance = DAT_TileMapState::instance.CertainPathLayer[_tile];
                if (this->searchQueue.currentDistance > MC_MAP_TILES_COUNT) {
                    return 0;
                }
                if (this->searchQueue.currentDistance > maxDistance) {
                    return 0;
                }
                for (int _direction = 0; _direction < CD_UPPER_LIMIT; _direction++) {
                    int const _next = DAT_TileMapState::instance.directionTranslationMatrix[_y][_direction] + _tile;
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
                    int const _unitID = DAT_TileMapState::instance.UnitLayer[_next];
                    // a visible enemy unit that is alive; the state tests are an if of their own because as one &&
                    // chain they change the register use of the loop
                    if (_unitID != 0
                        && DAT_GameState::instance.mapAndTime.playerTeams[playerID]
                            != DAT_GameState::instance.mapAndTime
                                .playerTeams[DAT_UnitsState::instance.units[_unitID].owner]) {
                        if (DAT_UnitsState::instance.units[_unitID].logicalState != ULS_INVISIBLE
                            && DAT_UnitsState::instance.units[_unitID].logicalState != ULS_REMOVE
                            && DAT_UnitsState::instance.units[_unitID].dying == 0) {
                            return _unitID;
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
