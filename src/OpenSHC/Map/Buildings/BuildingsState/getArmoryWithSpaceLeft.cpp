#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingType.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00422380
        // FUNCTION: STRONGHOLDCRUSADER 0x00422370
        uint BuildingsState::getArmoryWithSpaceLeft(
            uint targetBuildingID, undefined4 producedItemTypeUnk, int playerID, int resourceToDeposit)
        {
            if (targetBuildingID != 0) {
                return this->getArmoryIDIfSpaceLeft(targetBuildingID, producedItemTypeUnk, playerID, resourceToDeposit);
            }
            for (int buildingID = 1; buildingID < this->maxBuildingsCount; ++buildingID) {
                if (this->buildings[buildingID].buildingType == BT_ARMORY
                    && this->buildingIsAccessible(buildingID, 0) != 0
                    && this->getArmoryIDIfSpaceLeft(buildingID, producedItemTypeUnk, playerID, resourceToDeposit)
                        != 0) {
                    return buildingID;
                }
            }
            return 0;
        }

    }
}
}
