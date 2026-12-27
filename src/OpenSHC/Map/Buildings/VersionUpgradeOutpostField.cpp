#include "../Buildings.func.hpp"

#include "OpenSHC/Map/Buildings/Building.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Buildings::Building;
    using OpenSHC::Map::Buildings::BuildingLogicalState;
    using OpenSHC::Map::Buildings::BuildingType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041A720
    // FUNCTION: STRONGHOLDCRUSADER 0x0041A710
    void Buildings::VersionUpgradeOutpostField()
    {
        for (int buildingID = 1; buildingID < 2000; ++buildingID) {
            if (DAT_BuildingsState.buildings[buildingID].logicalState != (BuildingLogicalState)0
                && (DAT_BuildingsState.buildings[buildingID].buildingType
                        == OpenSHC::Map::Buildings::BT_OUTPOST_EUROPEAN
                    || DAT_BuildingsState.buildings[buildingID].buildingType
                        == OpenSHC::Map::Buildings::BT_OUTPOST_ARABIAN)) {
                DAT_BuildingsState.buildings[buildingID].garrisonTarget_OR_tetheredUnitCount = 0;
            }
        }
    }

}
}
