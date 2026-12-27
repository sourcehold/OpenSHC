#include "../AIVState.func.hpp"

#include "OpenSHC/AI/AIVStateConstants.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"

namespace OpenSHC {
namespace AI {

    // breadth first search from the campground for the grid cell with the best tree score
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004EE4D0
    // FUNCTION: STRONGHOLDCRUSADER 0x004EE140
    void AIVState::findAppropriateWoodCutterGridLocation(int playerID)
    {
        int bestScore = -100;
        uint bestX = -1;
        uint bestY = -1;
        this->algAIndex = 0;
        int foundCount = 0;
        this->visitCount = 1;
        this->algBIndex = 1;
        int const campX = DAT_GameState.playerDataArray[playerID]
                              .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                              .xEntry
            / 5;
        this->heatMapXArray[0] = campX;
        int const campY = DAT_GameState.playerDataArray[playerID]
                              .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND]
                              .yEntry
            / 5;
        this->heatMapYArray[0] = campY;
        this->buildingApproriateGridXPosition = -1;
        this->buildingAppropriateGridYPosition = -1;
        if (DAT_GameState.playerDataArray[playerID].algoTreeCooldown > 0) {
            --DAT_GameState.playerDataArray[playerID].algoTreeCooldown;
            return;
        }
        ++this->mapExtraInfo.algorithmIterationNumber;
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
                char const notInLargestArea = this->heatMaps[gridX][gridY].tilesNotPartOfLargestAreaCount;
                if (notInLargestArea >= AIVRS_UNUSABLE_TILES_LIMIT
                    || this->heatMaps[gridX][gridY].destructionBasedPlacementCooldown) {
                    continue;
                }
                if (notInLargestArea < AIVRS_WOOD_BLOCKED_TILES_BELOW && this->heatMaps[gridX][gridY].treeCount > 0) {
                    ++foundCount;
                    int score = this->heatMaps[gridX][gridY].treeCount * AIVWS_TREE_WEIGHT
                        - this->visitCount * AIVWS_DISTANCE_WEIGHT;
                    // prefer cells that were not used for a woodcutter recently
                    if (this->heatMaps[gridX][gridY].woodRelatedCountdownTo0) {
                        if (score > 0) {
                            score /= AIVWS_RECENTLY_USED_FACTOR;
                        } else {
                            score *= AIVWS_RECENTLY_USED_FACTOR;
                        }
                    }
                    if (score > bestScore) {
                        bestX = gridX;
                        bestY = gridY;
                        bestScore = score;
                    }
                    if (foundCount > AIVWS_ENOUGH_FOUND
                        || (foundCount > AIVWS_SOME_FOUND && this->visitCount > AIVWS_SOME_FOUND_DISTANCE)
                        || (foundCount > 0 && this->visitCount > AIVWS_ANY_FOUND_DISTANCE)) {
                        break;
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
        if (foundCount > 0) {
            this->buildingApproriateGridXPosition = bestX;
            this->buildingAppropriateGridYPosition = bestY;
            return;
        }
        DAT_GameState.playerDataArray[playerID].algoTreeCooldown = AIVCD_FAILED_SEARCH;
    }

}
}
