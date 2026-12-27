#include "../AIVState.func.hpp"

#include "OpenSHC/AI/AIVStateConstants.hpp"

#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"

namespace OpenSHC {
namespace AI {

    // breadth first search for the closest free grid cell
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004EEF60
    // FUNCTION: STRONGHOLDCRUSADER 0x004EEBD0
    void AIVState::findSuitableGridLocationFittingCriteria(uint gridX, uint gridY)
    {
        this->visitCount = 1;
        this->algAIndex = 0;
        this->algBIndex = 1;
        this->heatMapXArray[0] = gridX;
        this->heatMapYArray[0] = gridY;
        this->buildingApproriateGridXPosition = -1;
        this->buildingAppropriateGridYPosition = -1;
        if (gridX > 79 || gridY > 79 || this->heatMaps[gridX][gridY].isOutsideMap) {
            return;
        }
        ++this->mapExtraInfo.algorithmIterationNumber;
        this->heatMaps[gridX][gridY].algorithmIterationNumber = this->mapExtraInfo.algorithmIterationNumber;
        this->heatMaps[gridX][gridY].searchDistance = this->visitCount;

        while (this->algAIndex != this->algBIndex) {
            int const x = this->heatMapXArray[this->algAIndex];
            int const y = this->heatMapYArray[this->algAIndex];
            this->visitCount = this->heatMaps[x][y].searchDistance;
            for (int direction = 0; direction < 8; ++direction) {
                uint const candidateX
                    = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction].int_.xOffset + x;
                uint const candidateY
                    = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction].int_.yOffset + y;
                if (this->heatMaps[x][y].isOutsideMap && (candidateX > 79 || candidateY > 79)) {
                    continue;
                }
                int const notInLargestArea = this->heatMaps[candidateX][candidateY].tilesNotPartOfLargestAreaCount;
                if (this->heatMaps[candidateX][candidateY].algorithmIterationNumber
                    == this->mapExtraInfo.algorithmIterationNumber) {
                    continue;
                }
                this->heatMaps[candidateX][candidateY].algorithmIterationNumber
                    = this->mapExtraInfo.algorithmIterationNumber;
                if (notInLargestArea >= AIVRS_SPREAD_UNUSABLE_TILES_LIMIT) {
                    continue;
                }
                if (!this->heatMaps[candidateX][candidateY].terrainDiffHigherThan12
                    && !this->heatMaps[candidateX][candidateY].structureCount
                    && !this->heatMaps[candidateX][candidateY].isOutsideMap
                    && !this->heatMaps[candidateX][candidateY].destructionBasedPlacementCooldown
                    && !this->heatMaps[candidateX][candidateY].treeCount
                    && this->heatMaps[candidateX][candidateY].bouldersCount <= 0 && !notInLargestArea) {
                    this->buildingApproriateGridXPosition = candidateX;
                    this->buildingAppropriateGridYPosition = candidateY;
                    return;
                }
                this->heatMaps[candidateX][candidateY].searchDistance = this->visitCount + 1;
                this->heatMapXArray[this->algBIndex] = candidateX;
                this->heatMapYArray[this->algBIndex] = candidateY;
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
    }

}
}
