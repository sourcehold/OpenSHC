#include "../WildlifeState.func.hpp"

#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {

    using WindowsHelper::Enums::BOOLEnum;

    /*
      Builds a rally point path for the tribe. First BFS-floods field_0x50 outward from the tribe's unit position
      (derived from selectionTargetUnitID), restricted to cells in the same separateAreaID. Then greedily traces a
      path from the start cell by always stepping to the highest-scoring unvisited neighbour, recording each step as a
      rally point in the tribe's rallyPointArray. Returns 1 on success, 0 if the start cell has no field_0x50 value
      (unreachable or unscored area).      renamed by: Claude Sonnet 4.6
     */
    // FUNCTION: STRONGHOLDCRUSADER 0x0052CFE0
    BOOLEnum WildlifeState::buildRallyPointPathForTribe(int tribeID, int minimumScore)
    {
        // one pair of cell coordinates for the flood fill and the walk: the original shares their stack slots
        int cellY;
        int cellX;
        int x = DAT_UnitsState::instance.units[DAT_TribesState::instance.tribes[tribeID].selectionTargetUnitID].x / 10;
        int y = DAT_UnitsState::instance.units[DAT_TribesState::instance.tribes[tribeID].selectionTargetUnitID].y / 10;
        this->casDisRelated = minimumScore;
        this->candidateIndex = 0;
        this->candidateIndex2 = 1;
        if (this->grid[x][y].field_0x50 == 0) {
            return FALSE;
        }
        for (int row = 0; row < countof(this->grid[0]); row++) {
            for (int column = 0; column < countof(this->grid); column++) {
                this->grid[column][row].casDisRelated2 = 0;
                this->grid[column][row].field_0x3c = 0;
            }
        }
        this->DAT_Y10_Array_Section1034[0] = (short)y;
        this->DAT_X10_Array_Section1034[0] = (short)x;
        this->grid[x][y].casDisRelated2 = this->grid[x][y].field_0x50;
        int const areaID = this->grid[x][y].separateAreaID;
        while (this->candidateIndex != this->candidateIndex2) {
            cellX = this->DAT_X10_Array_Section1034[this->candidateIndex];
            cellY = this->DAT_Y10_Array_Section1034[this->candidateIndex];
            for (int direction = Enums::CD_NORTH; direction < Enums::CD_UPPER_LIMIT; direction++) {
                uint const neighbourX
                    = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[direction].int_.xOffset
                    + cellX;
                uint const neighbourY
                    = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[direction].int_.yOffset
                    + cellY;
                if (neighbourX <= countof(this->grid) - 1 && neighbourY <= countof(this->grid[0]) - 1
                    && this->grid[neighbourX][neighbourY].firstMember > 0
                    && areaID == this->grid[neighbourX][neighbourY].separateAreaID
                    && this->grid[neighbourX][neighbourY].field_0x50 > 0
                    && this->grid[neighbourX][neighbourY].casDisRelated2 == 0) {
                    this->grid[neighbourX][neighbourY].casDisRelated2 = this->grid[neighbourX][neighbourY].field_0x50;
                    this->DAT_X10_Array_Section1034[this->candidateIndex2] = (short)neighbourX;
                    this->DAT_Y10_Array_Section1034[this->candidateIndex2] = (short)neighbourY;
                    this->candidateIndex2 = this->candidateIndex2 + 1;
                    if (this->candidateIndex2 >= countof(this->DAT_X10_Array_Section1034)) {
                        this->candidateIndex2 = 0;
                    }
                }
            }
            this->candidateIndex = this->candidateIndex + 1;
            if (this->candidateIndex >= countof(this->DAT_X10_Array_Section1034)) {
                this->candidateIndex = 0;
            }
        }
        uint const rng = (byte)SEC_RNG::instance.currentNumber2 & 7;
        int threshold = minimumScore;
        DAT_TribesState::instance.tribes[tribeID].currentRallyPointIndex = 0;
        DAT_TribesState::instance.tribes[tribeID].rallyPointCount = 0;
        cellY = y;
        cellX = x;
        this->grid[x][y].field_0x3c = 1;
        this->grid[x][y].casDisRelated2 = 0;
        int bestDirection;
        do {
            bestDirection = -1;
            for (int k = 0; k < Enums::CD_UPPER_LIMIT; k++) {
                int direction = rng + k;
                if (direction >= Enums::CD_UPPER_LIMIT) {
                    direction = direction - Enums::CD_UPPER_LIMIT;
                }
                uint const neighbourX
                    = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[direction].int_.xOffset
                    + cellX;
                uint const neighbourY
                    = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[direction].int_.yOffset
                    + cellY;
                if (neighbourX <= countof(this->grid) - 1 && neighbourY <= countof(this->grid[0]) - 1
                    && this->grid[neighbourX][neighbourY].firstMember > 0
                    && this->grid[neighbourX][neighbourY].casDisRelated2 != 0
                    && this->grid[neighbourX][neighbourY].casDisRelated2 > threshold) {
                    int const distance = this->grid[neighbourX][neighbourY].casDisRelated2;
                    this->grid[neighbourX][neighbourY].casDisRelated2 = 0;
                    threshold = distance;
                    bestDirection = direction;
                }
            }
            if (bestDirection > -1) {
                cellX = cellX
                    + DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[bestDirection].int_.xOffset;
                cellY = cellY
                    + DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[bestDirection].int_.yOffset;
                this->grid[cellX][cellY].field_0x3c = 1;
                uint const tileY = cellY * 10 + 5;
                uint const tileX = cellX * 10 + 5;
                if (tileX <= MC_MAP_XY_LIMIT_INCLUSIVE && tileY <= MC_MAP_XY_LIMIT_INCLUSIVE
                    && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[tileY * MC_MAP_XY_LIMIT + tileX]
                        != 0) {
                    DAT_TribesState::instance.tribes[tribeID]
                        .rallyPointArray[DAT_TribesState::instance.tribes[tribeID].rallyPointCount][0]
                        = (short)cellX * 10 + 5;
                    DAT_TribesState::instance.tribes[tribeID]
                        .rallyPointArray[DAT_TribesState::instance.tribes[tribeID].rallyPointCount][1]
                        = (short)cellY * 10 + 5;
                    DAT_TribesState::instance.tribes[tribeID].rallyPointCount
                        = DAT_TribesState::instance.tribes[tribeID].rallyPointCount + 1;
                }
            }
        } while (bestDirection > -1);
        return TRUE;
    }

}
}
