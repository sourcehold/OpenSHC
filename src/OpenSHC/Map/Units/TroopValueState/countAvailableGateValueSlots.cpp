#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Enums/SiegeSpotScore.hpp"

#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051A650
        // FUNCTION: STRONGHOLDCRUSADER 0x0051A2D0
        void TroopValueState::countAvailableGateValueSlots(BOOLEnum includeAll, int playerID)
        {
            DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].gate2 = 0;
            for (int i = 0; i < DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].gateValuesCount; ++i) {
                if (DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].gateValuesArray[i].score
                        < Map::Enums::SSS_UNUSABLE_THRESHOLD
                    && (DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].gateValuesArray[i].unitID == 0
                        || includeAll)) {
                    ++DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].gate2;
                }
            }
        }

    }
}
}
