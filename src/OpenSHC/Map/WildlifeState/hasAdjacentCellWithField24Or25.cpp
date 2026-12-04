#include "../WildlifeState.func.hpp"

#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x0052D620
    BOOLEnum WildlifeState::hasAdjacentCellWithField24Or25(int cellX, int cellY)
    {
        // the four cardinal directions
        for (int direction = 0;
            direction < countof(DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix); direction += 2) {
            uint const x
                = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[direction].int_.xOffset + cellX;
            uint const y
                = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[direction].int_.yOffset + cellY;
            if (x <= countof(this->grid) - 1 && y <= countof(this->grid[0]) - 1 && this->grid[x][y].firstMember > 0
                && (this->grid[x][y].field_0x60 != 0 || this->grid[x][y].field_0x64 != 0)) {
                return TRUE;
            }
        }
        return FALSE;
    }

} // namespace Map
} // namespace OpenSHC
