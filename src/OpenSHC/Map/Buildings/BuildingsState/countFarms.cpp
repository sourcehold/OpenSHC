#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040AA20
        // FUNCTION: STRONGHOLDCRUSADER 0x0040AA10
        int BuildingsState::countFarms(int playerID, BOOLEnum excludeAIVPlaced)
        {
            int count = 0;
            for (int buildingID = 1; buildingID < this->maxBuildingsCount; ++buildingID) {
                if (this->buildings[buildingID].logicalState == BLS_NORMAL
                    && this->buildings[buildingID].owner == playerID
                    && (this->buildings[buildingID].buildingType == BT_WHEATFARM
                        || this->buildings[buildingID].buildingType == BT_APPLEFARM
                        || this->buildings[buildingID].buildingType == BT_DAIRYFARM)
                    && (!excludeAIVPlaced || this->buildings[buildingID].isAIVPlaced == 0)) {
                    ++count;
                }
            }
            return count;
        }

    }
}
}
