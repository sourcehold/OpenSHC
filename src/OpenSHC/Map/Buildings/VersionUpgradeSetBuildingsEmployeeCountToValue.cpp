#include "../Buildings.func.hpp"

#include "OpenSHC/Map/Buildings/Building.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Buildings::Building;
    using OpenSHC::Map::Buildings::BuildingLogicalState;

    // FUNCTION: STRONGHOLDCRUSADER 0x0041A390
    void Buildings::VersionUpgradeSetBuildingsEmployeeCountToValue()
    {
        for (int buildingID = 1; buildingID < 2000; ++buildingID) {
            if (DAT_BuildingsState::instance.buildings[buildingID].logicalState != (BuildingLogicalState)0) {
                DAT_BuildingsState::instance.buildings[buildingID].buildingTypeBasedEmployeeCount
                    = DAT_BuildingDefinedData::instance
                          .EmployeeCountPerBuildingType[DAT_BuildingsState::instance.buildings[buildingID].buildingType]
                          .shortValue;
            }
        }
    }

}
}
