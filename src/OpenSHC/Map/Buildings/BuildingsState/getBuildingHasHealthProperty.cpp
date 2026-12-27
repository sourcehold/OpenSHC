#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040B910
        // FUNCTION: STRONGHOLDCRUSADER 0x0040B900
        BOOLEnum BuildingsState::getBuildingHasHealthProperty(uint buildingID, int param_2)
        {
            if (buildingID == 0) {
                return FALSE;
            }
            switch (this->buildings[buildingID].buildingType) {
            case BT_GATEHOUSELARGE:
            case BT_GATEHOUSESMALL:
            case BT_TOWER1:
            case BT_TOWER2:
            case BT_TOWER3:
            case BT_TOWER4:
            case BT_TOWER5:
                return TRUE;
            default:
                return DAT_BuildingDefinedData.BuildingTypeHasHealth[this->buildings[buildingID].buildingType] != 0;
            }
        }

    }
}
}
