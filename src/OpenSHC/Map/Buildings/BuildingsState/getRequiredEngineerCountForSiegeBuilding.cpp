#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Buildings/BuildingsStateConstants.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00410210
        // FUNCTION: STRONGHOLDCRUSADER 0x00410200
        undefined4 BuildingsState::getRequiredEngineerCountForSiegeBuilding(int buildingID)
        {
            if (buildingID == 0) {
                return SECR_NO_BUILDING;
            }
            switch (this->buildings[buildingID].buildingType) {
            case BT_FIREBALLISTA:
            case BT_CATAPULT:
                return SECR_FIRE_BALLISTA;
            case BT_TREBUCHET:
                return SECR_TREBUCHET;
            case BT_SIEGE_TOWER:
            case BT_BATTERING_RAM:
                return SECR_SIEGE_TOWER;
            case BT_SHIELD:
                return SECR_PORTABLE_SHIELD;
            default:
                return 0;
            }
        }

    }
}
}
