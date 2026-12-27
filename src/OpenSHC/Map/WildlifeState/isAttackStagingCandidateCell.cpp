#include "../WildlifeState.func.hpp"

#include "OpenSHC/Map/Enums/CardinalDirection.hpp"
#include "OpenSHC/Map/WildlifeStateConstants.hpp"

#include "OpenSHC/Globals/DAT_TerrainDefinedData.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0052DAB0
    // FUNCTION: STRONGHOLDCRUSADER 0x0052D690
    BOOLEnum WildlifeState::isAttackStagingCandidateCell(int cellX, int cellY)
    {
        if (this->grid[cellX][cellY].unclaimedArea > ASCL_MAX_IMPASSABLE_TILES) {
            return FALSE;
        }
        if (this->grid[cellX][cellY].trees > ASCL_MAX_TREES) {
            return FALSE;
        }
        if (this->grid[cellX][cellY].firstMember < ASCL_MIN_MAP_TILES) {
            return FALSE;
        }
        for (int direction = OpenSHC::Map::Enums::CD_NORTH; direction < OpenSHC::Map::Enums::CD_UPPER_LIMIT;
            direction += 2) {
            uint const x = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction].int_.xOffset + cellX;
            uint const y = DAT_TerrainDefinedData.clockwiseCardinalTranslationMatrix[direction].int_.yOffset + cellY;
            if (x <= countof(this->grid) - 1 && y <= countof(this->grid[0]) - 1 && this->grid[x][y].firstMember > 0
                && this->grid[x][y].castleProximity != 0) {
                return TRUE;
            }
        }
        return FALSE;
    }

}
}
