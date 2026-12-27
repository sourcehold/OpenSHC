#include "../Buildings.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Buildings/Building.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Buildings::Building;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041A630
    // FUNCTION: STRONGHOLDCRUSADER 0x0041A620
    void Buildings::VersionUpgradeClearBuildings1000AndHigher()
    {
        for (int buildingID = 1000; buildingID < 2000; ++buildingID) {
            DAT_LowLevelMemory.fillMemory_ByteValue(
                sizeof(DAT_BuildingsState.buildings[buildingID]), 0, &DAT_BuildingsState.buildings[buildingID]);
        }
    }

}
}
