#include "../Buildings.func.hpp"

#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Buildings/Building.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Buildings::BuildingLogicalState;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041A2F0
    // FUNCTION: STRONGHOLDCRUSADER 0x0041A2E0
    void Buildings::VersionUpgradeTowerLogicLayer()
    {
        for (int buildingID = 1; buildingID < 2000; ++buildingID) {
            if (DAT_BuildingsState.buildings[buildingID].logicalState != (BuildingLogicalState)0
                && (DAT_BuildingsState.buildings[buildingID].buildingType == Buildings::BT_TOWER2
                    || DAT_BuildingsState.buildings[buildingID].buildingType == Buildings::BT_TOWER3
                    || DAT_BuildingsState.buildings[buildingID].buildingType == Buildings::BT_TOWER4
                    || DAT_BuildingsState.buildings[buildingID].buildingType == Buildings::BT_TOWER5)) {
                DAT_TileMapState.upgradeTowerLogicLayer(buildingID);
            }
        }
    }

}
}
