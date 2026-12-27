#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"

#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051B2A0
        // FUNCTION: STRONGHOLDCRUSADER 0x0051AF20
        int TroopValueState::findOrReserveArcherPointSlot(int tile)
        {
            DAT_TroopValueState.attackInfo.archerPointsNext = 0;
            for (int i = 1; i < countof(DAT_TroopValueState.attackInfo.archerPointArray) - 1; ++i) {
                if (DAT_TroopValueState.attackInfo.archerPointArray[i].tile == tile) {
                    return i;
                }
                if (DAT_TroopValueState.attackInfo.archerPointArray[i].tile == 0
                    && !DAT_TroopValueState.attackInfo.archerPointsNext) {
                    DAT_TroopValueState.attackInfo.archerPointsNext = i;
                }
            }
            return 0;
        }

    }
}
}
