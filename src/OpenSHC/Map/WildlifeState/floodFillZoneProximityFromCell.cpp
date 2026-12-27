#include "../WildlifeState.func.hpp"

#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/WildlifeStateConstants.hpp"

#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052DB40
    // FUNCTION: STRONGHOLDCRUSADER 0x0052D720
    void WildlifeState::floodFillZoneProximityFromCell(int cellX, int cellY, int strength)
    {
        this->candidateIndex2 = 1;
        this->currentFloodLevel = 1;
        this->DAT_X10_Array_Section1034[0] = cellX;
        this->DAT_Y10_Array_Section1034[0] = cellY;
        this->candidateIndex = 0;
        this->grid[cellX][cellY].castleProximity = strength;
        while (this->candidateIndex != this->candidateIndex2) {
            cellX = this->DAT_X10_Array_Section1034[this->candidateIndex];
            cellY = this->DAT_Y10_Array_Section1034[this->candidateIndex];
            this->currentFloodLevel = this->grid[cellX][cellY].castleProximity;
            if (this->currentFloodLevel <= 1) {
                return;
            }
            int const nextValue = this->currentFloodLevel - 1;
            for (int dir = OpenSHC::Map::Enums::CD_NORTH; dir < OpenSHC::Map::Enums::CD_UPPER_LIMIT; dir++) {
                uint const x = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[dir].int_.xOffset + cellX;
                uint const y = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[dir].int_.yOffset + cellY;
                if (x <= countof(this->grid) - 1 && y <= countof(this->grid[0]) - 1 && this->grid[x][y].firstMember > 0
                    && this->grid[x][y].unclaimedArea <= CPRX_MAX_IMPASSABLE_TILES
                    && this->grid[x][y].castleProximity < nextValue) {
                    this->grid[x][y].castleProximity = nextValue;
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
