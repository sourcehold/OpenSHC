#include "../Buildings.func.hpp"

#include "OpenSHC/Map/Buildings/Building.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Buildings::Building;
    using OpenSHC::Map::Buildings::BuildingLogicalState;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041A3D0
    // FUNCTION: STRONGHOLDCRUSADER 0x0041A3C0
    void Buildings::VersionUpgradeClearBuildingRefundAndBurnCountdown()
    {
        for (int buildingID = 1; buildingID < 2000; ++buildingID) {
            if (DAT_BuildingsState.buildings[buildingID].logicalState != (BuildingLogicalState)0) {
                DAT_BuildingsState.buildings[buildingID].suppressDestroyRefund = 0;
                DAT_BuildingsState.buildings[buildingID].burningWorkerCountdown = 0;
            }
        }
    }

}
}
