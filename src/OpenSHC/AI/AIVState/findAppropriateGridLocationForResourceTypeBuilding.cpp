#include "../AIVState.func.hpp"

#include "OpenSHC/AI/AIVStateConstants.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"

namespace OpenSHC {
namespace AI {

    // breadth first search from the campground for a grid cell with enough of the given resource
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004EE7C0
    // FUNCTION: STRONGHOLDCRUSADER 0x004EE430
    void AIVState::findAppropriateGridLocationForResourceTypeBuilding(
        int playerID, AIGridComputationResourceType resourceType)
    {
        this->visitCount = 1;
        this->algAIndex = 0;
        this->algBIndex = 1;
        this->buildingApproriateGridXPosition = -1;
        this->buildingAppropriateGridYPosition = -1;
        if (resourceType == AIGCRT_OIL) {
            if (DAT_GameState.playerDataArray[playerID].countPitchRigs
                >= DAT_GameState.playerDataArray[playerID].availableOilGridTiles) {
                return;
            }
            if (DAT_GameState.playerDataArray[playerID].algoOilCooldown > 0) {
                --DAT_GameState.playerDataArray[playerID].algoOilCooldown;
                return;
            }
        } else if (resourceType == AIGCRT_IRON) {
            if (DAT_GameState.playerDataArray[playerID].countIronMines
                >= DAT_GameState.playerDataArray[playerID].availableIronGridTiles) {
                return;
            }
            if (DAT_GameState.playerDataArray[playerID].algoIronCooldown > 0) {
                --DAT_GameState.playerDataArray[playerID].algoIronCooldown;
                return;
            }
        } else if (resourceType == AIGCRT_BOULDER) {
            if (DAT_GameState.playerDataArray[playerID].countStoneQuarries
                >= DAT_GameState.playerDataArray[playerID].availableBoulderGridTiles) {
                return;
            }
            if (DAT_GameState.playerDataArray[playerID].algoBoulderCooldown > 0) {
                --DAT_GameState.playerDataArray[playerID].algoBoulderCooldown;
                return;
            }
        }

        int const campX = DAT_GameState.playerDataArray[playerID]
                              .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                              .xEntry
            / 5;
        this->heatMapXArray[0] = campX;
        int const campY = DAT_GameState.playerDataArray[playerID]
                              .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                              .yEntry
            / 5;
        ++this->mapExtraInfo.algorithmIterationNumber;
        this->heatMapYArray[0] = campY;
        this->heatMaps[campX][campY].algorithmIterationNumber = this->mapExtraInfo.algorithmIterationNumber;
        this->heatMaps[campX][campY].searchDistance = this->visitCount;

        while (this->algAIndex != this->algBIndex) {
            int const x = this->heatMapXArray[this->algAIndex];
            int const y = this->heatMapYArray[this->algAIndex];
            this->visitCount = this->heatMaps[x][y].searchDistance;
            if (this->visitCount > AIVRS_MAX_SEARCH_DISTANCE) {
                break;
            }
            // only the four cardinal directions
            for (int direction = 0; direction < 8; direction += 2) {
                uint const gridX
                    = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction].int_.xOffset + x;
                uint const gridY
                    = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction].int_.yOffset + y;
                if (this->heatMaps[x][y].isOutsideMap && (gridX > 79 || gridY > 79)) {
                    continue;
                }
                if (this->heatMaps[gridX][gridY].algorithmIterationNumber
                    == this->mapExtraInfo.algorithmIterationNumber) {
                    continue;
                }
                this->heatMaps[gridX][gridY].algorithmIterationNumber = this->mapExtraInfo.algorithmIterationNumber;
                int const blockedCount = this->heatMaps[gridX][gridY].tilesNotPartOfLargestAreaCount
                    - this->heatMaps[gridX][gridY].impassableCount;
                if (blockedCount >= AIVRS_UNUSABLE_TILES_LIMIT) {
                    continue;
                }
                int const owner = this->heatMaps[gridX][gridY].tileOwnership;
                if ((blockedCount == 0 || resourceType == AIGCRT_IRON) && blockedCount <= AIVRS_IRON_MAX_BLOCKED_TILES
                    && !this->heatMaps[gridX][gridY].structureCount
                    && !this->heatMaps[gridX][gridY].destructionBasedPlacementCooldown
                    && (!this->heatMaps[gridX][gridY].tileOwnership
                        || DAT_GameState.mapAndTime.playerTeams[playerID]
                            == DAT_GameState.mapAndTime.playerTeams[owner])) {
                    if (resourceType == AIGCRT_OIL) {
                        if (this->heatMaps[gridX][gridY].oilCount > AIVRS_OIL_TILES_MORE_THAN
                            && this->heatMaps[gridX][gridY].marshCount >= AIVRS_MIN_MARSH_TILES
                            && this->heatMaps[gridX][gridY].highestTerrainHeight
                                    - this->heatMaps[gridX][gridY].lowestTerrainHeight
                                < AIVRS_HEIGHT_DIFFERENCE_BELOW) {
                            this->buildingApproriateGridXPosition = gridX;
                            this->buildingAppropriateGridYPosition = gridY;
                            return;
                        }
                    } else if (resourceType == AIGCRT_IRON) {
                        if (this->heatMaps[gridX][gridY].ironCount > AIVRS_IRON_TILES_MORE_THAN
                            && this->heatMaps[gridX][gridY].highestTerrainHeight
                                    - this->heatMaps[gridX][gridY].lowestTerrainHeight
                                < AIVRS_HEIGHT_DIFFERENCE_BELOW) {
                            this->buildingApproriateGridXPosition = gridX;
                            this->buildingAppropriateGridYPosition = gridY;
                            return;
                        }
                    } else if (resourceType == AIGCRT_BOULDER) {
                        if (this->heatMaps[gridX][gridY].bouldersCount >= AIVRS_MIN_BOULDER_TILES
                            && this->heatMaps[gridX][gridY].highestTerrainHeight
                                    - this->heatMaps[gridX][gridY].lowestTerrainHeight
                                < AIVRS_QUARRY_HEIGHT_DIFFERENCE_BELOW) {
                            this->buildingApproriateGridXPosition = gridX;
                            this->buildingAppropriateGridYPosition = gridY;
                            return;
                        }
                    }
                }
                this->heatMaps[gridX][gridY].searchDistance = this->visitCount + 1;
                this->heatMapXArray[this->algBIndex] = gridX;
                this->heatMapYArray[this->algBIndex] = gridY;
                ++this->algBIndex;
                if (this->algBIndex >= 6400) {
                    this->algBIndex = 0;
                }
            }
            ++this->algAIndex;
            if (this->algAIndex >= 6400) {
                this->algAIndex = 0;
            }
        }

        // nothing found, wait before searching again
        if (resourceType == AIGCRT_OIL) {
            DAT_GameState.playerDataArray[playerID].algoOilCooldown = AIVCD_FAILED_SEARCH;
            return;
        }
        if (resourceType == AIGCRT_IRON) {
            DAT_GameState.playerDataArray[playerID].algoIronCooldown = AIVCD_FAILED_SEARCH;
            return;
        }
        if (resourceType == AIGCRT_BOULDER) {
            DAT_GameState.playerDataArray[playerID].algoBoulderCooldown = AIVCD_FAILED_SEARCH;
        }
    }

}
}
