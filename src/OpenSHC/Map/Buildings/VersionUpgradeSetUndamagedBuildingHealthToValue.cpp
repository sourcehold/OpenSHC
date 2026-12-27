#include "../Buildings.func.hpp"

#include "OpenSHC/Map/Buildings/Building.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Buildings::Building;
    using OpenSHC::Map::Buildings::BuildingLogicalState;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041A070
    // FUNCTION: STRONGHOLDCRUSADER 0x0041A060
    void Buildings::VersionUpgradeSetUndamagedBuildingHealthToValue()
    {
        for (int buildingID = 1; buildingID < 2000; ++buildingID) {
            if (DAT_BuildingsState.buildings[buildingID].logicalState != (BuildingLogicalState)0
                && DAT_BuildingsState.buildings[buildingID].currentHealth
                    == DAT_BuildingsState.buildings[buildingID].maxHealth) {
                uint const health
                    = DAT_BuildingDefinedData.BuildingHP[(short)DAT_BuildingsState.buildings[buildingID].buildingType]
                          .ushortValue;
                DAT_BuildingsState.buildings[buildingID].maxHealth = health;
                DAT_BuildingsState.buildings[buildingID].currentHealth = health;
            }
        }
    }

}
}
