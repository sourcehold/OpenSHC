#include "../../Map.func.hpp"

#include "OpenSHC/Map/WildlifeState.func.hpp"

#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x0052D620
    BOOLEnum WildlifeState::hasAdjacentCellWithField24Or25(int param_1, int param_2)
    {
        // the four cardinal directions
        for (int direction = 0; direction < 8; direction += 2) {
            uint const x
                = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[direction].int_.xOffset + param_1;
            uint const y
                = DAT_TerrainDefinedData::instance.clockwiseCardinalTranslationMatrix[direction].int_.yOffset + param_2;
            if (x <= 39 && y <= 39 && this->grid[x][y].firstMember > 0
                && (this->grid[x][y].field_0x60 != 0 || this->grid[x][y].field_0x64 != 0)) {
                return TRUE;
            }
        }
        return FALSE;
    }

}
}
