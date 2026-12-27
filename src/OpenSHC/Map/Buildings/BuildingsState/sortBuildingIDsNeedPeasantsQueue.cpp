#include "../BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041C700
        // FUNCTION: STRONGHOLDCRUSADER 0x0041C6F0
        void BuildingsState::sortBuildingIDsNeedPeasantsQueue(int playerID)
        {
            // Bubble sorts the queue by idle time, then by building priority.
            if (this->DAT_CountOfBuildingsNeedPeasants <= 1) {
                return;
            }
            BOOLEnum const hasBurningBuilding = DAT_BuildingsState.playerHasBurningBuilding(playerID);
            for (BOOLEnum swapped = TRUE; swapped;) {
                swapped = FALSE;
                for (int i = 0; i < this->DAT_CountOfBuildingsNeedPeasants - 1; ++i) {
                    int const previous = this->DAT_BuildingIDsNeedPeasantsQueue[i];
                    int const current = this->DAT_BuildingIDsNeedPeasantsQueue[i + 1];
                    if (this->buildings[previous].workerLossCountdown > this->buildings[current].workerLossCountdown) {
                        this->DAT_BuildingIDsNeedPeasantsQueue[i] = current;
                        this->DAT_BuildingIDsNeedPeasantsQueue[i + 1] = previous;
                        swapped = TRUE;
                    } else if (this->getBuildingPriority(this->buildings[current].buildingType, hasBurningBuilding)
                            < this->getBuildingPriority(this->buildings[previous].buildingType, hasBurningBuilding)
                        && this->buildings[current].workerLossCountdown
                            <= this->buildings[previous].workerLossCountdown) {
                        this->DAT_BuildingIDsNeedPeasantsQueue[i] = current;
                        this->DAT_BuildingIDsNeedPeasantsQueue[i + 1] = previous;
                        swapped = TRUE;
                    }
                }
            }
        }

    }
}
}
