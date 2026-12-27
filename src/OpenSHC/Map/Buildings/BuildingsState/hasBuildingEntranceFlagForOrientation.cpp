#include "../BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040B730
        // FUNCTION: STRONGHOLDCRUSADER 0x0040B720
        BOOLEnum BuildingsState::hasBuildingEntranceFlagForOrientation(int buildingID)
        {
            if (DAT_TileMapState.mapOrientation == 0) {
                if (DAT_BuildingsState.buildings[buildingID].sideBordersWall[1]) {
                    return TRUE;
                }
            } else if (DAT_TileMapState.mapOrientation == 2) {
                if (DAT_BuildingsState.buildings[buildingID].sideBordersWall[2]) {
                    return TRUE;
                }
            } else if (DAT_TileMapState.mapOrientation == 4) {
                if (DAT_BuildingsState.buildings[buildingID].sideBordersWall[3]) {
                    return TRUE;
                }
            } else if (DAT_TileMapState.mapOrientation == 6) {
                if (DAT_BuildingsState.buildings[buildingID].sideBordersWall[0]) {
                    return TRUE;
                }
            }
            return FALSE;
        }

    }
}
}
