#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"

#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051B440
        // FUNCTION: STRONGHOLDCRUSADER 0x0051B0C0
        int TroopValueState::getSupportPointIndex(int tile)
        {
            DAT_TroopValueState.attackInfo.supportPointsNext = 0;
            for (int i = 1; i < countof(DAT_TroopValueState.attackInfo.supportPointsArray) - 1; ++i) {
                if (DAT_TroopValueState.attackInfo.supportPointsArray[i].tile == tile) {
                    return i;
                }
                if (DAT_TroopValueState.attackInfo.supportPointsArray[i].tile == 0
                    && !DAT_TroopValueState.attackInfo.supportPointsNext) {
                    DAT_TroopValueState.attackInfo.supportPointsNext = i;
                }
            }
            return 0;
        }

    }
}
}
