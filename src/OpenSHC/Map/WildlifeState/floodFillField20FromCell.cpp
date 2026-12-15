#include "../WildlifeState.func.hpp"

#include "OpenSHC/Map/Enums/CardinalDirection.hpp"

#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x0052C810
    void WildlifeState::floodFillField20FromCell(int seedX, int seedY, int seedValue)
    {
        this->candidateIndex2 = 1;
        this->casDisRelated = 1;
        this->DAT_X10_Array_Section1034[0] = seedX;
        this->DAT_Y10_Array_Section1034[0] = seedY;
        this->candidateIndex = 0;
        this->grid[seedX][seedY].field_0x50 = seedValue;
        for (; this->candidateIndex != this->candidateIndex2;) {
            seedX = this->DAT_X10_Array_Section1034[this->candidateIndex];
            seedY = this->DAT_Y10_Array_Section1034[this->candidateIndex];
            this->casDisRelated = this->grid[seedX][seedY].field_0x50;
            if (this->casDisRelated <= 1) {
                return;
            }
            int const nextValue = this->casDisRelated - 1;
            for (int dir = OpenSHC::Map::Enums::CD_NORTH; dir < OpenSHC::Map::Enums::CD_UPPER_LIMIT; dir++) {
                uint const x
                    = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[dir].int_.xOffset + seedX;
                uint const y
                    = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[dir].int_.yOffset + seedY;
                if (x <= countof(this->grid) - 1 && y <= countof(this->grid[0]) - 1 && this->grid[x][y].firstMember > 0
                    && this->grid[x][y].field_0x50 < nextValue) {
                    this->grid[x][y].field_0x50 = nextValue;
                    this->DAT_X10_Array_Section1034[this->candidateIndex2] = x;
                    this->DAT_Y10_Array_Section1034[this->candidateIndex2] = y;
                    this->candidateIndex2++;
                    if (this->candidateIndex2 >= countof(this->DAT_X10_Array_Section1034)) {
                        this->candidateIndex2 = 0;
                    }
                }
            }
            this->candidateIndex++;
            if (this->candidateIndex >= countof(this->DAT_X10_Array_Section1034)) {
                this->candidateIndex = 0;
            }
        }
    }

}
}
