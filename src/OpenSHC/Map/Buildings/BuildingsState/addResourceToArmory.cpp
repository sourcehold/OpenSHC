#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsStateConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADER 0x0041BCA0
        void BuildingsState::addResourceToArmory(ResourceType resourceType, int playerID, int amount)
        {
            for (int buildingID = 1; buildingID < this->maxBuildingsCount; ++buildingID) {
                if (this->getArmoryIDIfSpaceLeft(buildingID, resourceType, playerID, amount) != 0) {
                    DAT_BuildingsState.addResourceToStockpile(
                        buildingID, this->buildings[buildingID].uid, resourceType, amount, SBC_ARMORY, 1);
                    return;
                }
            }
            for (int buildingID = 1; buildingID < this->maxBuildingsCount; ++buildingID) {
                while (this->getArmoryIDIfSpaceLeft(buildingID, resourceType, playerID, 1) != 0) {
                    DAT_BuildingsState.addResourceToStockpile(
                        buildingID, this->buildings[buildingID].uid, resourceType, 1, SBC_ARMORY, 1);
                    amount -= 1;
                    if (amount == 0) {
                        return;
                    }
                }
            }
        }

    }
}
}
