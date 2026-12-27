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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0049C800
        // FUNCTION: STRONGHOLDCRUSADER 0x0049C690
        void PathFindingState::computeTotalUnitsWithinDistance(
            int playerID, int sameTeamUnits, int someLogicalTileProperty, int tile, int distance)
        {
            this->calculations++;
            this->ALGO_TotalTroopValue = 0;
            this->ALGO_TotalTroopCount = 0;
            this->firstFoundUnitID = 0;
            this->searchGeneration++;
            if (this->searchGeneration > Enums::PFC_SEARCH_GENERATION_LIMIT) {
                this->searchGeneration = 1;
                DAT_LowLevelMemory.fillMemory_ByteValue(
                    sizeof(DAT_TileMapState.WalkLayer), 0, DAT_TileMapState.WalkLayer);
            }
            this->searchQueue.readIndex = 0;
            this->searchQueue.writeIndex = 1;
            this->searchQueue.currentDistance = 1;
            this->searchQueue.yQueue[0] = (short)DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
            this->searchQueue.tilesQueue[0] = tile;
            DAT_TileMapState.CertainPathLayer[tile] = (short)this->searchQueue.currentDistance;
            DAT_TileMapState.WalkLayer[this->searchQueue.tilesQueue[0]] = (short)this->searchGeneration;
            while (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
                // the original keeps the current tile in the parameter's stack slot
                tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                if ((uint)tile > MC_MAP_TILES_COUNT_MIN_1) {
                    return;
                }
                int y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                for (int unitID = DAT_TileMapState.UnitLayer[tile]; unitID != 0;
                    unitID = DAT_UnitsState.units[unitID].nextUnitOnTheSameTile) {
                    // sameTeamUnits 1 counts the player's team, 0 every other team, anything else all units
                    if (sameTeamUnits == 1) {
                        if (DAT_GameState.mapAndTime.playerTeams[playerID]
                            == DAT_GameState.mapAndTime.playerTeams[DAT_UnitsState.units[unitID].owner]) {
                        } else {
                            continue;
                        }
                    } else if (sameTeamUnits == 0
                        && DAT_GameState.mapAndTime.playerTeams[playerID]
                            == DAT_GameState.mapAndTime.playerTeams[DAT_UnitsState.units[unitID].owner]) {
                        continue;
                    }
                    if (DAT_UnitsState.units[unitID].owner == 0 || DAT_UnitsState.units[unitID].dying != 0) {
                        continue;
                    }
                    int const troopValue = DAT_TroopValueState.getValueOfTroopType(
                        (OpenSHC::Map::Units::UnitType)(int)(short)DAT_UnitsState.units[unitID].unitType);
                    this->ALGO_TotalTroopValue += troopValue;
                    this->ALGO_TotalTroopCount++;
                    if (this->firstFoundUnitID == 0) {
                        this->firstFoundUnitID = unitID;
                    }
                }
                this->searchQueue.currentDistance = DAT_TileMapState.CertainPathLayer[tile];
                if (this->searchQueue.currentDistance > MC_MAP_TILES_COUNT) {
                    return;
                }
                if (this->searchQueue.currentDistance > distance) {
                    return;
                }
                byte const pathLinkage = DAT_TileMapState.PathLinkageLayer[tile];
                for (int direction = 0; direction < CD_UPPER_LIMIT; ++direction) {
                    int const neighbour = DAT_TileMapState.directionTranslationMatrix[y][direction] + tile;
                    if (DAT_TileMapState.WalkLayer[neighbour] == this->searchGeneration) {
                        continue;
                    }
                    // with someLogicalTileProperty set only linked neighbours count, otherwise all but the map border
                    if (someLogicalTileProperty != 0) {
                        if ((DAT_ClimbLogicDefinedData.BitFlagHelperForPathLinkage[direction] & pathLinkage) == 0) {
                            continue;
                        }
                    } else if ((DAT_TileMapState.LogicLayer[neighbour] & (L_BORDER | L_BORDER_EDGE)) != 0) {
                        continue;
                    }
                    DAT_TileMapState.CertainPathLayer[neighbour] = (short)this->searchQueue.currentDistance + 1;
                    DAT_TileMapState.WalkLayer[neighbour] = (short)this->searchGeneration;
                    this->searchQueue.yQueue[this->searchQueue.writeIndex]
                        = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction].short_.yOffset + y;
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
