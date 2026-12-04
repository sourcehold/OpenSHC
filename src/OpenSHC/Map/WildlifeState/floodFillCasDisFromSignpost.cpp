#include "../WildlifeState.func.hpp"

#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x0052D9D0
    void WildlifeState::floodFillCasDisFromSignpost()
    {
        int const x = DAT_GameState::instance.mapAndTime
                          .signpostEntryData[DAT_TroopValueState::instance.attackInfo.field_0x469d4]
                          .x
            / MC_MAP_SECTOR_SIZE;
        int const y = DAT_GameState::instance.mapAndTime
                          .signpostEntryData[DAT_TroopValueState::instance.attackInfo.field_0x469d4]
                          .y
            / MC_MAP_SECTOR_SIZE;
        this->casDisRelated = 1;
        this->candidateIndex = 0;
        this->candidateIndex2 = 1;
        for (int row = 0; row < countof(this->grid[0]); row++) {
            for (int column = 0; column < countof(this->grid); column++) {
                this->grid[column][row].casDisRelated2 = 0;
                this->grid[column][row].field_0x74 = 0;
            }
        }
        this->DAT_Y10_Array_Section1034[0] = (short)y;
        this->DAT_X10_Array_Section1034[0] = (short)x;
        int const areaID = this->grid[x][y].separateAreaID;
        this->grid[x][y].casDisRelated2 = 1;
        for (; this->candidateIndex != this->candidateIndex2;) {
            int const candidateX = this->DAT_X10_Array_Section1034[this->candidateIndex];
            int const candidateY = this->DAT_Y10_Array_Section1034[this->candidateIndex];
            this->casDisRelated = this->grid[candidateX][candidateY].casDisRelated2;
            if (this->casDisRelated >= 100) {
                break;
            }
            int const level = this->casDisRelated + 1;
            for (int direction = 0;
                direction < countof(DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix); direction++) {
                uint const neighbourX
                    = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[direction].int_.xOffset
                    + candidateX;
                uint const neighbourY
                    = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[direction].int_.yOffset
                    + candidateY;
                if (neighbourX > countof(this->grid) - 1 || neighbourY > countof(this->grid[0]) - 1
                    || this->grid[neighbourX][neighbourY].firstMember <= 0
                    || areaID != this->grid[neighbourX][neighbourY].separateAreaID
                    || this->grid[neighbourX][neighbourY].unknownNonZero01 != 0
                    || this->grid[neighbourX][neighbourY].casDisRelated2 != 0) {
                    continue;
                }
                this->grid[neighbourX][neighbourY].casDisRelated2 = level;
                this->grid[neighbourX][neighbourY].field_0x74++;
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
