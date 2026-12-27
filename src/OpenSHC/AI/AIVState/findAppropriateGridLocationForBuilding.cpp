#include "../AIVState.func.hpp"

#include "OpenSHC/AI/AIVStateConstants.hpp"

#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"

namespace OpenSHC {
namespace AI {

    // breadth first search for a grid cell whose eight neighbours are all free
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004EF1A0
    // FUNCTION: STRONGHOLDCRUSADER 0x004EEE10
    void AIVState::findAppropriateGridLocationForBuilding(uint gridX, uint gridY)
    {
        this->visitCount = 1;
        this->algAIndex = 0;
        this->algBIndex = 1;
        this->heatMapXArray[0] = gridX;
        this->heatMapYArray[0] = gridY;
        this->buildingApproriateGridXPosition = -1;
        this->buildingAppropriateGridYPosition = -1;
        // the start cell first, then the cell of each round. Declared inside the loop only, the match is lost
        uint x = gridX;
        uint y = gridY;
        if (x > 79 || y > 79 || this->heatMaps[x][y].isOutsideMap) {
            return;
        }
        ++this->mapExtraInfo.algorithmIterationNumber;
        this->heatMaps[x][y].algorithmIterationNumber = this->mapExtraInfo.algorithmIterationNumber;
        this->heatMaps[x][y].searchDistance = this->visitCount;

        while (this->algAIndex != this->algBIndex) {
            int freeCount = 0;
            x = this->heatMapXArray[this->algAIndex];
            y = this->heatMapYArray[this->algAIndex];
            if (!this->heatMaps[x][y].tilesNotPartOfLargestAreaCount) {
                freeCount = 1;
            }
            this->visitCount = (char)this->heatMaps[x][y].searchDistance;
            for (int direction = 0; direction < 8; ++direction) {
                uint const candidateX
                    = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction].int_.xOffset + x;
                uint const candidateY
                    = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction].int_.yOffset + y;
                if (this->heatMaps[x][y].isOutsideMap && (candidateX > 79 || candidateY > 79)) {
                    continue;
                }
                int const notInLargestArea
                    = (char)this->heatMaps[candidateX][candidateY].tilesNotPartOfLargestAreaCount;
                if (!this->heatMaps[candidateX][candidateY].terrainDiffHigherThan12
                    && !this->heatMaps[candidateX][candidateY].structureCount
                    && !this->heatMaps[candidateX][candidateY].isOutsideMap
                    && !this->heatMaps[candidateX][candidateY].destructionBasedPlacementCooldown
                    && !this->heatMaps[candidateX][candidateY].treeCount
                    && (char)this->heatMaps[candidateX][candidateY].bouldersCount <= 0 && !notInLargestArea) {
                    ++freeCount;
                }
                if (this->heatMaps[candidateX][candidateY].algorithmIterationNumber
                    == this->mapExtraInfo.algorithmIterationNumber) {
                    continue;
                }
                this->heatMaps[candidateX][candidateY].algorithmIterationNumber
                    = this->mapExtraInfo.algorithmIterationNumber;
                if (notInLargestArea >= AIVRS_SPREAD_UNUSABLE_TILES_LIMIT) {
                    continue;
                }
                this->heatMaps[candidateX][candidateY].searchDistance = this->visitCount + 1;
                this->heatMapXArray[this->algBIndex] = candidateX;
                this->heatMapYArray[this->algBIndex] = candidateY;
                ++this->algBIndex;
                if ((int)this->algBIndex >= 6400) {
                    this->algBIndex = 0;
                }
            }
            if (freeCount == 9) {
                // the result is the last visited neighbour (direction 7)
                int const resultY = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[7].int_.yOffset + y;
                int const resultX = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[7].int_.xOffset + x;
                this->buildingApproriateGridXPosition = resultX;
                this->buildingAppropriateGridYPosition = resultY;
                return;
            }
            ++this->algAIndex;
            if ((int)this->algAIndex >= 6400) {
                this->algAIndex = 0;
            }
        }
    }

}
}
