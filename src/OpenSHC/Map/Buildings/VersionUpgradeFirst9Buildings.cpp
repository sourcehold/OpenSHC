#include "../Buildings.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041A0B0
    // FUNCTION: STRONGHOLDCRUSADER 0x0041A0A0
    void Buildings::VersionUpgradeFirst9Buildings()
    {
        for (int buildingID = 1; buildingID < 9; ++buildingID) {
            DAT_BuildingsState.setupBarracksCampgroundPositions(buildingID);
            DAT_BuildingsState.setupMercenaryPostCampgroundPositions(buildingID);
        }
    }

}
}
