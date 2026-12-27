#include "../WildlifeState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"

#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

    using AI::Tribes::AITribeType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052CED0
    // FUNCTION: STRONGHOLDCRUSADER 0x0052CAB0
    void WildlifeState::findAndSetNewRallyPointForDeerAndLions(int tribeID, int always2or3or5, int always0or1)
    {
        // one pair of cell coordinates serves both the flood fill and the walk, as in the original: its stack
        // slots are shared that way
        int cellY;
        int cellX;
        int const unitID = DAT_TribesState.tribes[tribeID].selectionTargetUnitID;
        int x = DAT_UnitsState.units[unitID].x / 10;
        int y = DAT_UnitsState.units[unitID].y / 10;
        this->currentFloodLevel = always2or3or5;
        this->candidateIndex = 0;
        this->candidateIndex2 = 1;
        for (int row = 0; row < 40; row++) {
            for (int column = 0; column < 40; column++) {
                this->grid[column][row].floodLevel = 0;
                this->grid[column][row].isOnRallyPath = 0;
            }
        }
        this->DAT_Y10_Array_Section1034[0] = (short)y;
        this->DAT_X10_Array_Section1034[0] = (short)x;
        this->grid[x][y].floodLevel = always2or3or5;
        int const areaID = this->grid[x][y].separateAreaID;
        while (this->candidateIndex != this->candidateIndex2) {
            cellX = this->DAT_X10_Array_Section1034[this->candidateIndex];
            cellY = this->DAT_Y10_Array_Section1034[this->candidateIndex];
            this->currentFloodLevel = this->grid[cellX][cellY].floodLevel;
            if (this->currentFloodLevel <= 1) {
                break;
            }
            int const level = this->currentFloodLevel - 1;
            for (int direction = 0; direction < 8; direction++) {
                uint const neighbourX
                    = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction].int_.xOffset + cellX;
                uint const neighbourY
                    = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction].int_.yOffset + cellY;
                if (neighbourX > 39 || neighbourY > 39 || this->grid[neighbourX][neighbourY].firstMember <= 0
                    || areaID != this->grid[neighbourX][neighbourY].separateAreaID) {
                    continue;
                }
                if (!always0or1) {
                    if (this->grid[neighbourX][neighbourY].dangerProximity != 0) {
                        continue;
                    }
                    // 13: the wildlife tribe
                    if (DAT_TribesState.tribes[tribeID].tribeType == 13) {
                        if (this->grid[neighbourX][neighbourY].deerCount != 0) {
                            continue;
                        }
                        if (this->grid[neighbourX][neighbourY].lionCount != 0) {
                            continue;
                        }
                    }
                } else {
                    if (this->grid[neighbourX][neighbourY].unstalkedUnitCount != 0
                        || this->grid[neighbourX][neighbourY].buildingTiles != 0) {
                        continue;
                    }
                    if (this->grid[neighbourX][neighbourY].lionCount != 0) {
                        continue;
                    }
                }
                if (this->grid[neighbourX][neighbourY].floodLevel < level) {
                    this->grid[neighbourX][neighbourY].floodLevel = level;
                    this->DAT_X10_Array_Section1034[this->candidateIndex2] = (short)neighbourX;
                    this->DAT_Y10_Array_Section1034[this->candidateIndex2] = (short)neighbourY;
                    this->candidateIndex2++;
                    if (this->candidateIndex2 >= 1600) {
                        this->candidateIndex2 = 0;
                    }
                }
            }
            this->candidateIndex++;
            if (this->candidateIndex >= 1600) {
                this->candidateIndex = 0;
            }
        }
        cellY = y;
        cellX = x;
        uint const rng = (byte)SEC_RNG.currentNumber2 & 7;
        int threshold = always2or3or5;
        DAT_TribesState.tribes[tribeID].currentRallyPointIndex = 0;
        DAT_TribesState.tribes[tribeID].rallyPointCount = 0;
        this->grid[cellX][cellY].isOnRallyPath = 1;
        this->grid[cellX][cellY].floodLevel = 0;
        for (;;) {
            int bestDirection = -1;
            for (int k = 0; k < 8; k++) {
                int direction = rng + k;
                if (direction >= 8) {
                    direction -= 8;
                }
                uint const neighbourX
                    = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction].int_.xOffset + cellX;
                uint const neighbourY
                    = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction].int_.yOffset + cellY;
                if (neighbourX <= 39 && neighbourY <= 39 && this->grid[neighbourX][neighbourY].firstMember > 0
                    && this->grid[neighbourX][neighbourY].floodLevel != 0
                    && this->grid[neighbourX][neighbourY].floodLevel < threshold) {
                    int const distance = this->grid[neighbourX][neighbourY].floodLevel;
                    this->grid[neighbourX][neighbourY].floodLevel = 0;
                    threshold = distance;
                    bestDirection = direction;
                }
            }
            if (bestDirection <= -1) {
                return;
            }
            cellX += DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[bestDirection].int_.xOffset;
            cellY += DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[bestDirection].int_.yOffset;
            this->grid[cellX][cellY].isOnRallyPath = 1;
            // y first, and the call computes both again: with tileX and tileY passed on, tileY moves behind the test
            uint const tileY = cellY * 10 + 5;
            uint const tileX = cellX * 10 + 5;
            if (DAT_ViewportRenderState.xyAreValid(tileX, tileY)) {
                DAT_PathFindingState.findNearbyTileInArea(areaID, cellX * 10 + 5, cellY * 10 + 5);
                DAT_TribesState.tribes[tribeID].rallyPointArray[DAT_TribesState.tribes[tribeID].rallyPointCount][0]
                    = (short)DAT_PathFindingState.climbX;
                DAT_TribesState.tribes[tribeID].rallyPointArray[DAT_TribesState.tribes[tribeID].rallyPointCount][1]
                    = (short)DAT_PathFindingState.climbY;
                DAT_TribesState.tribes[tribeID].rallyPointCount++;
            }
        }
    }

}
}
