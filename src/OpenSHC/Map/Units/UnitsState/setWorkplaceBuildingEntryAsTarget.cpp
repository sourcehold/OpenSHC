#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00534810
        // FUNCTION: STRONGHOLDCRUSADER 0x005343F0
        BOOLEnum UnitsState::setWorkplaceBuildingEntryAsTarget(int unitID, int entryAngleUnk)
        {
            int _buildingID = this->units[unitID].workplaceBuildingID_1;
            if (DAT_BuildingsState.buildings[_buildingID].uid == this->units[unitID].workplaceBuildingUID) {
                if (DAT_BuildingsState.buildingIsAccessible(_buildingID, entryAngleUnk) != 0) {
                    this->units[unitID].targetX_2 = DAT_BuildingsState.buildings[_buildingID].buildingEntryX;
                    this->units[unitID].targetY_2 = DAT_BuildingsState.buildings[_buildingID].buildingEntryY;
                    return TRUE;
                }
            }
            return FALSE;
        }

    }
}
}
