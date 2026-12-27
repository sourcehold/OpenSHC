#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingsStateConstants.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040F050
        // FUNCTION: STRONGHOLDCRUSADER 0x0040F040
        void BuildingsState::setDairyFarmCheeseCounter(int playerID)
        {
            for (int buildingID = 0; buildingID < this->maxBuildingsCount; ++buildingID) {
                if (this->buildings[buildingID].logicalState != 0 && this->buildings[buildingID].owner == playerID
                    && this->buildings[buildingID].buildingType == BT_DAIRYFARM) {
                    this->buildings[buildingID].flagonsOfAleOrCheeseOrReleaseDogs = FDEV_MAD_COWS_NO_NEW_COW_TICKS;
                }
            }
        }

    }
}
}
