#include "../TroopValueState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051AE90
        // FUNCTION: STRONGHOLDCRUSADER 0x0051AB10
        void TroopValueState::countAvailableArcherValueSlots(BOOLEnum includeOccupied)
        {
            DAT_TroopValueState.attackInfo.arch3 = 0;
            for (int i = 0; i < DAT_TroopValueState.attackInfo.arch2; ++i) {
                int const buildingID = DAT_TroopValueState.attackInfo.arch2ValuesArray[i].buildingID;
                if (DAT_BuildingsState.buildings[buildingID].adjacentSpecialArea < 9999
                    && (DAT_TroopValueState.attackInfo.arch2ValuesArray[i].unitID == 0 || includeOccupied)) {
                    DAT_TroopValueState.attackInfo.arch3++;
                }
            }
        }

    }
}
}
