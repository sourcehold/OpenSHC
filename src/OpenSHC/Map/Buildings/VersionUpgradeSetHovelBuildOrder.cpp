#include "../Buildings.func.hpp"

#include "OpenSHC/Map/Buildings/Building.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Buildings::BuildingLogicalState;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041A350
    // FUNCTION: STRONGHOLDCRUSADER 0x0041A340
    void Buildings::VersionUpgradeSetHovelBuildOrder()
    {
        short buildOrder = 0;
        for (int buildingID = 1; buildingID < 2000; ++buildingID) {
            if (DAT_BuildingsState.buildings[buildingID].logicalState != (BuildingLogicalState)0
                && DAT_BuildingsState.buildings[buildingID].buildingType == Buildings::BT_HOVEL) {
                DAT_BuildingsState.buildings[buildingID].buildMonthOrBuildOrder = buildOrder;
                buildOrder += 1;
                DAT_BuildingsState.buildings[buildingID].hovelVisualStyle = 0;
                DAT_BuildingsState.buildings[buildingID].field_0x286 = 0;
            }
        }
    }

}
}
