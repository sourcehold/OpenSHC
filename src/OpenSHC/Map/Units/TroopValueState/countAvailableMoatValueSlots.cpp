#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Enums/SiegeSpotScore.hpp"

#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051AAA0
        // FUNCTION: STRONGHOLDCRUSADER 0x0051A720
        void TroopValueState::countAvailableMoatValueSlots(BOOLEnum includeAll, int playerID)
        {
            DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].moat3 = 0;
            for (int i = 0; i < DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].moat2; ++i) {
                if (DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].moatValuesArray[i].score
                        < Map::Enums::SSS_UNUSABLE_THRESHOLD
                    && (DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].moatValuesArray[i].unitID == 0
                        || includeAll)) {
                    ++DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].moat3;
                }
            }
        }

    }
}
}
