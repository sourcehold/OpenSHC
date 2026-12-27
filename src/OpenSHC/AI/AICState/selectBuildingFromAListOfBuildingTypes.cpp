#include "../AICState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CDD00
    // FUNCTION: STRONGHOLDCRUSADER 0x004CDAB0
    int AICState::selectBuildingFromAListOfBuildingTypes(int playerID)
    {
        // Pick the targetable building whose type comes first in BuildingTargetPrioritySet1
        int selectedBuildingID = 0;
        int bestPriority = 46;
        for (int i = 0; i < DAT_GameState.playerDataArray[playerID].top100TargetableBuildingsTracker; i++) {
            int const buildingID = DAT_GameState.playerDataArray[playerID].top100TargetableBuildings[i];
            if (buildingID == 0) {
                continue;
            }
            for (int j = 0; j < bestPriority; j++) {
                if (DAT_BuildingsState.buildings[buildingID].buildingType
                    == DAT_SkirmishDefinedData.BuildingTargetPrioritySet1[j]) {
                    // Found a better match; lowering the bound also ends this loop
                    bestPriority = j;
                    selectedBuildingID = buildingID;
                }
            }
        }

        return selectedBuildingID;
    }

}
}
