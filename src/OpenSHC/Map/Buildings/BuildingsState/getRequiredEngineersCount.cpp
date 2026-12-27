#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingsStateConstants.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00418ED0
        // FUNCTION: STRONGHOLDCRUSADER 0x00418EC0
        int BuildingsState::getRequiredEngineersCount(int buildingID)
        {
            if (this->buildings[buildingID].buildingType == BT_TREBUCHET) {
                return SECR_TREBUCHET - this->buildings[buildingID].currentEmployeeCount;
            }
            if (this->buildings[buildingID].buildingType == BT_CATAPULT) {
                return SECR_CATAPULT - this->buildings[buildingID].currentEmployeeCount;
            }
            if (this->buildings[buildingID].buildingType == BT_FIREBALLISTA) {
                return SECR_FIRE_BALLISTA - this->buildings[buildingID].currentEmployeeCount;
            }
            if (this->buildings[buildingID].buildingType == BT_SIEGE_TOWER) {
                return SECR_SIEGE_TOWER - this->buildings[buildingID].currentEmployeeCount;
            }
            if (this->buildings[buildingID].buildingType == BT_BATTERING_RAM) {
                return SECR_BATTERING_RAM - this->buildings[buildingID].currentEmployeeCount;
            }
            if (this->buildings[buildingID].buildingType == BT_SHIELD) {
                return SECR_PORTABLE_SHIELD - this->buildings[buildingID].currentEmployeeCount;
            }
            return 0;
        }

    }
}
}
