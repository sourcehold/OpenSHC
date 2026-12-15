#include "../WildlifeState.func.hpp"

#include "OpenSHC/Map/Enums/CardinalDirection.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x0052DD20
    int WildlifeState::getDistanceFromAttackSignpostToZoneProximity()
    {
        int cellX = DAT_GameState::instance.mapAndTime
                        .signpostEntryData[DAT_TroopValueState::instance.attackInfo.field_0x469d4]
                        .x
            / 10;
        int cellY = DAT_GameState::instance.mapAndTime
                        .signpostEntryData[DAT_TroopValueState::instance.attackInfo.field_0x469d4]
                        .y
            / 10;
        this->casDisRelated = 1;
        this->candidateIndex = 0;
        this->candidateIndex2 = 1;
        for (int y = 0; y < countof(this->grid[0]); y++) {
            for (int x = 0; x < countof(this->grid); x++) {
                this->grid[x][y].casDisRelated2 = 0;
            }
        }
        this->DAT_Y10_Array_Section1034[0] = cellY;
        this->DAT_X10_Array_Section1034[0] = cellX;
        int const areaID = this->grid[cellX][cellY].separateAreaID;
        this->grid[cellX][cellY].casDisRelated2 = 1;
        for (; this->candidateIndex != this->candidateIndex2;) {
            cellX = this->DAT_X10_Array_Section1034[this->candidateIndex];
            cellY = this->DAT_Y10_Array_Section1034[this->candidateIndex];
            this->casDisRelated = this->grid[cellX][cellY].casDisRelated2;
            if (this->casDisRelated >= 100) {
                return 0;
            }
            int const nextValue = this->casDisRelated + 1;
            for (int dir = OpenSHC::Map::Enums::CD_NORTH; dir < OpenSHC::Map::Enums::CD_UPPER_LIMIT; dir++) {
                uint const x
                    = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[dir].int_.xOffset + cellX;
                uint const y
                    = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[dir].int_.yOffset + cellY;
                if (x <= countof(this->grid) - 1 && y <= countof(this->grid[0]) - 1 && this->grid[x][y].firstMember > 0
                    && areaID == this->grid[x][y].separateAreaID) {
                    if (this->grid[x][y].unknownNonZero01 != 0) {
                        return this->casDisRelated;
                    }
                    if (this->grid[x][y].casDisRelated2 == 0) {
                        this->grid[x][y].casDisRelated2 = nextValue;
                        this->DAT_X10_Array_Section1034[this->candidateIndex2] = x;
                        this->DAT_Y10_Array_Section1034[this->candidateIndex2] = y;
                        this->candidateIndex2++;
                        if (this->candidateIndex2 >= countof(this->DAT_X10_Array_Section1034)) {
                            this->candidateIndex2 = 0;
                        }
                    }
                }
            }
            this->candidateIndex++;
            if (this->candidateIndex >= countof(this->DAT_X10_Array_Section1034)) {
                this->candidateIndex = 0;
            }
        }
        return 0;
    }

}
}
