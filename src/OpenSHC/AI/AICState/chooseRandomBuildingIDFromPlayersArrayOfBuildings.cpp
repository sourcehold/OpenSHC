#include "../AICState.func.hpp"

#include "OpenSHC/AI/AICStateConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CDD70
    // FUNCTION: STRONGHOLDCRUSADER 0x004CDB20
    int AICState::chooseRandomBuildingIDFromPlayersArrayOfBuildings(int playerID)
    {
        int const rng = SEC_RNG.currentNumber2 & 7;
        int chosenBuildingID = 0;
        int chosenPriority = countof(DAT_SkirmishDefinedData.BuildingTargetPrioritySet1);
        for (int i = 0; i < DAT_GameState.playerDataArray[playerID].top100TargetableBuildingsTracker; ++i) {
            int const buildingID = DAT_GameState.playerDataArray[playerID].top100TargetableBuildings[i];
            if (buildingID == 0)
                continue;

            // The stores stay in each arm: one shared copy behind the three tests loses the match.
            for (int j = 0; j < chosenPriority; ++j) {
                if (rng <= ATBC_SET3_MAX_ROLL) {
                    if (DAT_BuildingsState.buildings[buildingID].buildingType
                        == DAT_SkirmishDefinedData.BuildingTargetPrioritySet3[j]) {
                        chosenPriority = j;
                        chosenBuildingID = buildingID;
                    }
                } else if (rng <= ATBC_SET2_MAX_ROLL) {
                    if (DAT_BuildingsState.buildings[buildingID].buildingType
                        == DAT_SkirmishDefinedData.BuildingTargetPrioritySet2[j]) {
                        chosenPriority = j;
                        chosenBuildingID = buildingID;
                    }
                } else {
                    if (DAT_BuildingsState.buildings[buildingID].buildingType
                        == DAT_SkirmishDefinedData.BuildingTargetPrioritySet1[j]) {
                        chosenPriority = j;
                        chosenBuildingID = buildingID;
                    }
                }
            }
        }
        return chosenBuildingID;
    }

}
}
