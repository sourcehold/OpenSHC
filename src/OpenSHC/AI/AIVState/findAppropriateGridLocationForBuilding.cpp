#include "../AIVState.func.hpp"

#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"

namespace OpenSHC {
namespace AI {

    // breadth first search for a grid cell whose eight neighbours are all free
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
        // compared against the last index: `>= countof(...)` measured 93.8% instead of 99.3%
        if (gridX > countof(this->heatMaps) - 1 || gridY > countof(this->heatMaps[0]) - 1
            || this->heatMaps[gridX][gridY].isNotNearEdgeUnk) {
            return;
        }
        ++this->mapExtraInfo.algorithmIterationNumber;
        this->heatMaps[gridX][gridY].algorithmIterationNumber = this->mapExtraInfo.algorithmIterationNumber;
        this->heatMaps[gridX][gridY].algorithmVisitCountUnk = this->visitCount;

        for (; this->algAIndex != this->algBIndex;) {
            int freeCount = 0;
            int const x = this->heatMapXArray[this->algAIndex];
            int const y = this->heatMapYArray[this->algAIndex];
            if (!this->heatMaps[x][y].tilesNotPartOfLargestAreaCount) {
                freeCount = 1;
            }
            this->visitCount = this->heatMaps[x][y].algorithmVisitCountUnk;
            for (int direction = 0;
                direction < countof(DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix); ++direction) {
                uint const candidateX
                    = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[direction].int_.xOffset + x;
                uint const candidateY
                    = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[direction].int_.yOffset + y;
                if (this->heatMaps[x][y].isNotNearEdgeUnk
                    && (candidateX > countof(this->heatMaps) - 1 || candidateY > countof(this->heatMaps[0]) - 1)) {
                    continue;
                }
                int const notInLargestArea = this->heatMaps[candidateX][candidateY].tilesNotPartOfLargestAreaCount;
                if (!this->heatMaps[candidateX][candidateY].terrainDiffHigherThan12
                    && !this->heatMaps[candidateX][candidateY].structureCount
                    && !this->heatMaps[candidateX][candidateY].isNotNearEdgeUnk
                    && !this->heatMaps[candidateX][candidateY].destructionBasedPlacementCooldown
                    && !this->heatMaps[candidateX][candidateY].treeCount
                    && this->heatMaps[candidateX][candidateY].bouldersCount <= 0 && !notInLargestArea) {
                    ++freeCount;
                }
                if (this->heatMaps[candidateX][candidateY].algorithmIterationNumber
                    == this->mapExtraInfo.algorithmIterationNumber) {
                    continue;
                }
                this->heatMaps[candidateX][candidateY].algorithmIterationNumber
                    = this->mapExtraInfo.algorithmIterationNumber;
                if (notInLargestArea >= 15) {
                    continue;
                }
                this->heatMaps[candidateX][candidateY].algorithmVisitCountUnk = this->visitCount + 1;
                this->heatMapXArray[this->algBIndex] = candidateX;
                this->heatMapYArray[this->algBIndex] = candidateY;
                ++this->algBIndex;
                if (this->algBIndex >= countof(this->heatMapXArray)) {
                    this->algBIndex = 0;
                }
            }
            if (freeCount == 9) {
                // the result is the last visited neighbour (direction 7)
                int const resultY
                    = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[7].int_.yOffset + y;
                int const resultX
                    = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[7].int_.xOffset + x;
                this->buildingApproriateGridXPosition = resultX;
                this->buildingAppropriateGridYPosition = resultY;
                return;
            }
            ++this->algAIndex;
            if (this->algAIndex >= countof(this->heatMapXArray)) {
                this->algAIndex = 0;
            }
        }
    }

} // namespace AI
} // namespace OpenSHC
