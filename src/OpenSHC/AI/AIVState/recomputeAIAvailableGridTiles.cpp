#include "../AIVState.func.hpp"

#include "OpenSHC/AI/AIVStateConstants.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"

namespace OpenSHC {
namespace AI {

    // counts the grid cells around the campground that are usable for the resource buildings
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004EEBC0
    // FUNCTION: STRONGHOLDCRUSADER 0x004EE830
    void AIVState::recomputeAIAvailableGridTiles(int playerID)
    {
        DAT_GameState.playerDataArray[playerID].algoTreeCooldown = -1;
        DAT_GameState.playerDataArray[playerID].algoOasisCooldown = -1;
        DAT_GameState.playerDataArray[playerID].algoBoulderCooldown = -1;
        DAT_GameState.playerDataArray[playerID].algoIronCooldown = -1;
        DAT_GameState.playerDataArray[playerID].algoOilCooldown = -1;
        DAT_GameState.playerDataArray[playerID].availableTreeGridTiles = 0;
        DAT_GameState.playerDataArray[playerID].availableOasisGridTiles = 0;
        DAT_GameState.playerDataArray[playerID].availableBoulderGridTiles = 0;
        DAT_GameState.playerDataArray[playerID].availableIronGridTiles = 0;
        DAT_GameState.playerDataArray[playerID].availableOilGridTiles = 0;
        this->visitCount = 1;
        this->algBIndex = 1;
        this->algAIndex = 0;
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
                int const impassable = this->heatMaps[gridX][gridY].impassableCount;
                this->heatMaps[gridX][gridY].algorithmIterationNumber = this->mapExtraInfo.algorithmIterationNumber;
                int const blockedCount = this->heatMaps[gridX][gridY].tilesNotPartOfLargestAreaCount - impassable;
                if (blockedCount >= AIVRS_UNUSABLE_TILES_LIMIT) {
                    continue;
                }
                if (this->heatMaps[gridX][gridY].oilCount > AIVRS_OIL_TILES_MORE_THAN
                    && this->heatMaps[gridX][gridY].marshCount >= AIVRS_MIN_MARSH_TILES && blockedCount == 0) {
                    if (this->heatMaps[gridX][gridY].highestTerrainHeight
                            - this->heatMaps[gridX][gridY].lowestTerrainHeight
                        < AIVRS_HEIGHT_DIFFERENCE_BELOW) {
                        ++DAT_GameState.playerDataArray[playerID].availableOilGridTiles;
                    }
                } else if (this->heatMaps[gridX][gridY].ironCount > AIVRS_IRON_TILES_MORE_THAN
                    && blockedCount <= AIVRS_IRON_MAX_BLOCKED_TILES) {
                    if (this->heatMaps[gridX][gridY].highestTerrainHeight
                            - this->heatMaps[gridX][gridY].lowestTerrainHeight
                        < AIVRS_HEIGHT_DIFFERENCE_BELOW) {
                        ++DAT_GameState.playerDataArray[playerID].availableIronGridTiles;
                    }
                } else if (this->heatMaps[gridX][gridY].bouldersCount >= AIVRS_MIN_BOULDER_TILES && blockedCount == 0) {
                    if (this->heatMaps[gridX][gridY].highestTerrainHeight
                            - this->heatMaps[gridX][gridY].lowestTerrainHeight
                        < AIVRS_QUARRY_HEIGHT_DIFFERENCE_BELOW) {
                        ++DAT_GameState.playerDataArray[playerID].availableBoulderGridTiles;
                    }
                } else if (this->heatMaps[gridX][gridY].treeCount > 0
                    && blockedCount < AIVRS_WOOD_BLOCKED_TILES_BELOW) {
                    if (this->heatMaps[gridX][gridY].highestTerrainHeight
                            - this->heatMaps[gridX][gridY].lowestTerrainHeight
                        < AIVRS_HEIGHT_DIFFERENCE_BELOW) {
                        ++DAT_GameState.playerDataArray[playerID].availableTreeGridTiles;
                    }
                } else if (this->heatMaps[gridX][gridY].oasisScrubCount >= AIVRS_MIN_OASIS_SCRUB_TILES
                    && this->heatMaps[gridX][gridY].oasisThickScrubCount >= AIVRS_MIN_OASIS_THICK_SCRUB_TILES
                    && blockedCount == 0
                    && this->heatMaps[gridX][gridY].highestTerrainHeight
                            - this->heatMaps[gridX][gridY].lowestTerrainHeight
                        < AIVRS_HEIGHT_DIFFERENCE_BELOW) {
                    ++DAT_GameState.playerDataArray[playerID].availableOasisGridTiles;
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

        // allow searching right away if there is anything to find
        if (DAT_GameState.playerDataArray[playerID].availableTreeGridTiles > 0) {
            DAT_GameState.playerDataArray[playerID].algoTreeCooldown = 0;
        }
        if (DAT_GameState.playerDataArray[playerID].availableOasisGridTiles > 0) {
            DAT_GameState.playerDataArray[playerID].algoOasisCooldown = 0;
        }
        if (DAT_GameState.playerDataArray[playerID].availableBoulderGridTiles > 0) {
            DAT_GameState.playerDataArray[playerID].algoBoulderCooldown = 0;
        }
        if (DAT_GameState.playerDataArray[playerID].availableIronGridTiles > 0) {
            DAT_GameState.playerDataArray[playerID].algoIronCooldown = 0;
        }
        if (DAT_GameState.playerDataArray[playerID].availableOilGridTiles > 0) {
            DAT_GameState.playerDataArray[playerID].algoOilCooldown = 0;
        }
    }

}
}
