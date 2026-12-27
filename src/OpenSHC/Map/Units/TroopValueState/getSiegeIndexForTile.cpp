#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"

#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051B5C0
        // FUNCTION: STRONGHOLDCRUSADER 0x0051B240
        int TroopValueState::getSiegeIndexForTile(int tile)
        {
            DAT_TroopValueState.attackInfo.tentPointsNext = 0;
            for (int i = 1; i < countof(DAT_TroopValueState.attackInfo.tentPointsValues) - 1; ++i) {
                if (DAT_TroopValueState.attackInfo.tentPointsValues[i].tile == tile) {
                    return i;
                }
                if (DAT_TroopValueState.attackInfo.tentPointsValues[i].tile == 0
                    && !DAT_TroopValueState.attackInfo.tentPointsNext) {
                    DAT_TroopValueState.attackInfo.tentPointsNext = i;
                }
            }
            return 0;
        }

    }
}
}
