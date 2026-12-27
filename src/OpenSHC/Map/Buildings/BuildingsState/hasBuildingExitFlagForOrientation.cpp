#include "../BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040B7C0
        // FUNCTION: STRONGHOLDCRUSADER 0x0040B7B0
        BOOLEnum BuildingsState::hasBuildingExitFlagForOrientation(int buildingID)
        {
            if (DAT_TileMapState.mapOrientation == 0) {
                if (DAT_BuildingsState.buildings[buildingID].sideBordersWall[2]) {
                    return TRUE;
                }
            } else if (DAT_TileMapState.mapOrientation == 2) {
                if (DAT_BuildingsState.buildings[buildingID].sideBordersWall[3]) {
                    return TRUE;
                }
            } else if (DAT_TileMapState.mapOrientation == 4) {
                if (DAT_BuildingsState.buildings[buildingID].sideBordersWall[0]) {
                    return TRUE;
                }
            } else if (DAT_TileMapState.mapOrientation == 6) {
                if (DAT_BuildingsState.buildings[buildingID].sideBordersWall[1]) {
                    return TRUE;
                }
            }
            return FALSE;
        }

    }
}
}
