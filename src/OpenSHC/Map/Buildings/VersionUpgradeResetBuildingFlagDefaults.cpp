#include "../Buildings.func.hpp"

#include "OpenSHC/Map/Buildings/Building.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Buildings::BuildingLogicalState;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041A110
    // FUNCTION: STRONGHOLDCRUSADER 0x0041A100
    void Buildings::VersionUpgradeResetBuildingFlagDefaults()
    {
        for (int buildingID = 1; buildingID < 2000; ++buildingID) {
            if (DAT_BuildingsState.buildings[buildingID].logicalState != (BuildingLogicalState)0) {
                DAT_BuildingsState.buildings[buildingID].flag1
                    = DAT_BuildingDefinedData
                          .BuildingFlag1Defaults[DAT_BuildingsState.buildings[buildingID].buildingType]
                          .shortValue;
                DAT_BuildingsState.buildings[buildingID].flag2
                    = DAT_BuildingDefinedData
                          .BuildingFlag2Defaults[DAT_BuildingsState.buildings[buildingID].buildingType]
                          .shortValue;
            }
        }
    }

}
}
