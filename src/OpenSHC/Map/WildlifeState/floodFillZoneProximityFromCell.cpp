#include "../WildlifeState.func.hpp"

#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x0052D720
    void WildlifeState::floodFillZoneProximityFromCell(int cellX, int cellY, int strength)
    {
        this->candidateIndex2 = 1;
        this->casDisRelated = 1;
        this->DAT_X10_Array_Section1034[0] = (short)cellX;
        this->DAT_Y10_Array_Section1034[0] = (short)cellY;
        this->candidateIndex = 0;
        this->grid[cellX][cellY].unknownNonZero01 = strength;
        for (; this->candidateIndex != this->candidateIndex2;) {
            cellX = this->DAT_X10_Array_Section1034[this->candidateIndex];
            cellY = this->DAT_Y10_Array_Section1034[this->candidateIndex];
            this->casDisRelated = this->grid[cellX][cellY].unknownNonZero01;
            if (this->casDisRelated <= 1) {
                break;
            }
            int const level = this->casDisRelated - 1;
            for (int direction = 0;
                direction < countof(DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix); direction++) {
                uint const neighbourX
                    = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[direction].int_.xOffset
                    + cellX;
                uint const neighbourY
                    = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[direction].int_.yOffset
                    + cellY;
                if (neighbourX > countof(this->grid) - 1 || neighbourY > countof(this->grid[0]) - 1
                    || this->grid[neighbourX][neighbourY].firstMember <= 0
                    || this->grid[neighbourX][neighbourY].unclaimedArea > 10
                    || this->grid[neighbourX][neighbourY].unknownNonZero01 >= level) {
                    continue;
                }
                this->grid[neighbourX][neighbourY].unknownNonZero01 = level;
                this->DAT_X10_Array_Section1034[this->candidateIndex2] = (short)neighbourX;
                this->DAT_Y10_Array_Section1034[this->candidateIndex2] = (short)neighbourY;
                this->candidateIndex2++;
                if (this->candidateIndex2 >= countof(this->DAT_X10_Array_Section1034)) {
                    this->candidateIndex2 = 0;
                }
            }
            this->candidateIndex++;
            if (this->candidateIndex >= countof(this->DAT_X10_Array_Section1034)) {
                this->candidateIndex = 0;
            }
        }
    }

} // namespace Map
} // namespace OpenSHC
