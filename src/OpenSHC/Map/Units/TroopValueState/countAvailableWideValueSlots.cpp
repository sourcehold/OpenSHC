#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Enums/SiegeSpotScore.hpp"

#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051A8D0
        // FUNCTION: STRONGHOLDCRUSADER 0x0051A550
        void TroopValueState::countAvailableWideValueSlots(BOOLEnum includeAll, int playerID)
        {
            DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].wide3 = 0;
            for (int i = 0; i < DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].wide2; ++i) {
                if (DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].wideValuesArray[i].score
                        < Map::Enums::SSS_UNUSABLE_THRESHOLD
                    && (DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].wideValuesArray[i].unitID == 0
                        || includeAll)) {
                    ++DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].wide3;
                }
            }
        }

    }
}
}
