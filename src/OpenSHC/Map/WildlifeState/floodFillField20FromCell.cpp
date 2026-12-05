#include "../../Map.func.hpp"

#include "OpenSHC/Map/WildlifeState.func.hpp"

#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x0052C810
    void WildlifeState::floodFillField20FromCell(int cellX, int cellY, int strength)
    {
        this->candidateIndex2 = 1;
        this->casDisRelated = 1;
        this->DAT_X10_Array_Section1034[0] = (short)cellX;
        this->DAT_Y10_Array_Section1034[0] = (short)cellY;
        this->candidateIndex = 0;
        this->grid[cellX][cellY].field_0x50 = strength;
        while (this->candidateIndex != this->candidateIndex2) {
            cellX = this->DAT_X10_Array_Section1034[this->candidateIndex];
            cellY = this->DAT_Y10_Array_Section1034[this->candidateIndex];
            this->casDisRelated = this->grid[cellX][cellY].field_0x50;
            if (this->casDisRelated <= 1) {
                break;
            }
            int const level = this->casDisRelated - 1;
            for (int direction = 0; direction < 8; direction++) {
                uint const neighbourX
                    = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[direction].int_.xOffset
                    + cellX;
                uint const neighbourY
                    = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[direction].int_.yOffset
                    + cellY;
                if (neighbourX > 39 || neighbourY > 39 || this->grid[neighbourX][neighbourY].firstMember <= 0
                    || this->grid[neighbourX][neighbourY].field_0x50 >= level) {
                    continue;
                }
                this->grid[neighbourX][neighbourY].field_0x50 = level;
                this->DAT_X10_Array_Section1034[this->candidateIndex2] = (short)neighbourX;
                this->DAT_Y10_Array_Section1034[this->candidateIndex2] = (short)neighbourY;
                this->candidateIndex2 = this->candidateIndex2 + 1;
                if (this->candidateIndex2 >= 1600) {
                    this->candidateIndex2 = 0;
                }
            }
            this->candidateIndex = this->candidateIndex + 1;
            if (this->candidateIndex >= 1600) {
                this->candidateIndex = 0;
            }
        }
    }

}
}
