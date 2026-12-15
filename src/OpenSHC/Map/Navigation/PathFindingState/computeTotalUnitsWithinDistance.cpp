#include "../PathFindingState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/Navigation/Enums/PathFindingConstants.hpp"

#include "OpenSHC/Globals/DAT_ClimbLogicDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::Enums::CD_UPPER_LIMIT;
        using OpenSHC::Map::LogicHelpers::L_BORDER;
        using OpenSHC::Map::LogicHelpers::L_BORDER_EDGE;

        // FUNCTION: STRONGHOLDCRUSADER 0x0049C690
        void PathFindingState::computeTotalUnitsWithinDistance(
            int playerID, int sameTeamUnits, int someLogicalTileProperty, int tile, int distance)
        {
            this->calculations++;
            this->ALGO_TotalTroopValue = 0;
            this->ALGO_TotalTroopCount = 0;
            this->field_0x64 = 0;
            this->searchGeneration++;
            if (this->searchGeneration > Enums::PFC_SEARCH_GENERATION_LIMIT) {
                this->searchGeneration = 1;
                MACRO_CALL_MEMBER(OpenSHC::IO::LowLevelMemory_Func::fillMemory_ByteValue, DAT_LowLevelMemory::ptr)(
                    sizeof(DAT_TileMapState::instance.WalkLayer), 0, DAT_TileMapState::instance.WalkLayer);
            }
            this->searchQueue.readIndex = 0;
            this->searchQueue.writeIndex = 1;
            this->searchQueue.currentDistance = 1;
            this->searchQueue.yQueue[0]
                = (short)DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[tile];
            this->searchQueue.tilesQueue[0] = tile;
            DAT_TileMapState::instance.CertainPathLayer[tile] = (short)this->searchQueue.currentDistance;
            DAT_TileMapState::instance.WalkLayer[this->searchQueue.tilesQueue[0]] = (short)this->searchGeneration;
            for (; this->searchQueue.readIndex != this->searchQueue.writeIndex;) {
                // the original keeps the current tile in the parameter's stack slot
                tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if ((uint)tile > MC_MAP_TILES_COUNT_MIN_1) {
                    return;
                }
                int y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                for (int unitID = DAT_TileMapState::instance.UnitLayer[tile]; unitID != 0;
                    unitID = DAT_UnitsState::instance.units[unitID].nextUnitOnTheSameTile) {
                    // sameTeamUnits 1 counts the player's team, 0 every other team, anything else all units
                    if (sameTeamUnits == 1) {
                        if (DAT_GameState::instance.mapAndTime.playerTeams[playerID]
                            == DAT_GameState::instance.mapAndTime
                                .playerTeams[DAT_UnitsState::instance.units[unitID].owner]) {
                        } else {
                            continue;
                        }
                    } else if (sameTeamUnits == 0
                        && DAT_GameState::instance.mapAndTime.playerTeams[playerID]
                            == DAT_GameState::instance.mapAndTime
                                .playerTeams[DAT_UnitsState::instance.units[unitID].owner]) {
                        continue;
                    }
                    if (DAT_UnitsState::instance.units[unitID].owner == 0
                        || DAT_UnitsState::instance.units[unitID].dying != 0) {
                        continue;
                    }
                    int const troopValue = MACRO_CALL_MEMBER(
                        OpenSHC::Map::Units::TroopValueState_Func::getValueOfTroopType, DAT_TroopValueState::ptr)(
                        (OpenSHC::Map::Units::UnitType)(int)(short)DAT_UnitsState::instance.units[unitID].unitType);
                    this->ALGO_TotalTroopValue += troopValue;
                    this->ALGO_TotalTroopCount++;
                    if (this->field_0x64 == 0) {
                        this->field_0x64 = unitID;
                    }
                }
                this->searchQueue.currentDistance = DAT_TileMapState::instance.CertainPathLayer[tile];
                if (this->searchQueue.currentDistance > MC_MAP_TILES_COUNT) {
                    return;
                }
                if (this->searchQueue.currentDistance > distance) {
                    return;
                }
                byte const pathLinkage = DAT_TileMapState::instance.PathLinkageLayer[tile];
                for (int direction = 0; direction < CD_UPPER_LIMIT; ++direction) {
                    int const neighbour = DAT_TileMapState::instance.directionTranslationMatrix[y][direction] + tile;
                    if (DAT_TileMapState::instance.WalkLayer[neighbour] == this->searchGeneration) {
                        continue;
                    }
                    // with someLogicalTileProperty set only linked neighbours count, otherwise all but the map border
                    if (someLogicalTileProperty != 0) {
                        if ((DAT_ClimbLogicDefinedData::instance.BitFlagHelperForPathLinkage[direction] & pathLinkage)
                            == 0) {
                            continue;
                        }
                    } else if ((DAT_TileMapState::instance.LogicLayer[neighbour] & (L_BORDER | L_BORDER_EDGE)) != 0) {
                        continue;
                    }
                    DAT_TileMapState::instance.CertainPathLayer[neighbour]
                        = (short)this->searchQueue.currentDistance + 1;
                    DAT_TileMapState::instance.WalkLayer[neighbour] = (short)this->searchGeneration;
                    this->searchQueue.yQueue[this->searchQueue.writeIndex]
                        = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[direction].short_.yOffset
                        + y;
                    this->searchQueue.tilesQueue[this->searchQueue.writeIndex] = neighbour;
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
        }

    }
}
}
