#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"

#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051A440
        // FUNCTION: STRONGHOLDCRUSADER 0x0051A0C0
        void TroopValueState::countAvailablePeopleValueSlots(BOOLEnum includeOccupied)
        {
            DAT_TroopValueState.attackInfo.people3 = 0;
            for (int i = 0; i < DAT_TroopValueState.attackInfo.people2; ++i) {
                if (DAT_TroopValueState.attackInfo.peopleValuesArray[i].unitID == 0 || includeOccupied) {
                    ++DAT_TroopValueState.attackInfo.people3;
                }
            }
        }

    }
}
}
