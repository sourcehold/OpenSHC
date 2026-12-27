#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Game {

    using Map::Buildings::BuildingLogicalState;

    // NOTE: returns stable where the horse was taken from?

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00459B60
    // FUNCTION: STRONGHOLDCRUSADER 0x00459930
    int GameStateStructures::takeHorseFromStableForUnit(int playerID, int unitID)
    {
        for (int buildingID = 1; buildingID < DAT_BuildingsState.maxBuildingsCount; ++buildingID) {
            if (DAT_BuildingsState.buildings[buildingID].logicalState != (BuildingLogicalState)0
                && DAT_BuildingsState.buildings[buildingID].logicalState != Map::Buildings::BLS_REMOVE
                && DAT_BuildingsState.buildings[buildingID].buildingType == Map::Buildings::BT_STABLES
                && DAT_BuildingsState.buildings[buildingID].owner == playerID
                && DAT_BuildingsState.buildings[buildingID].numberOfAnimals
                    > DAT_BuildingsState.buildings[buildingID].garrisonTarget_OR_tetheredUnitCount) {
                --this->playerDataArray[playerID].availableHorses;
                DAT_BuildingsState.validateBuildingTetheredUnits(buildingID);
                for (int tetherSlot = 0; tetherSlot < 4; ++tetherSlot) {
                    if (DAT_BuildingsState.buildings[buildingID].insideUnitID[tetherSlot] == 0) {
                        DAT_BuildingsState.buildings[buildingID].insideUnitID[tetherSlot] = unitID;
                        DAT_BuildingsState.buildings[buildingID].insideUnitUID[tetherSlot]
                            = DAT_UnitsState.units[unitID].uid;
                        DAT_BuildingsState.buildings[buildingID].garrisonTarget_OR_tetheredUnitCount++;
                        return buildingID;
                    }
                }
                return buildingID;
            }
        }
        return 0;
    }

}
}
