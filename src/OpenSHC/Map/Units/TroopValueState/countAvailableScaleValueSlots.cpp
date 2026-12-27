#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Enums/SiegeSpotScore.hpp"

#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051A160
        // FUNCTION: STRONGHOLDCRUSADER 0x00519DE0
        void TroopValueState::countAvailableScaleValueSlots(BOOLEnum includeAll, int playerID)
        {
            DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].scale3 = 0;
            for (int i = 0; i < DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].scale2; ++i) {
                if (DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].scaleValuesArray[i].score
                        < Map::Enums::SSS_UNUSABLE_THRESHOLD
                    && (DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].scaleValuesArray[i].unitID == 0
                        || includeAll)) {
                    ++DAT_TroopValueState.attackInfo.playerInfo[playerID - 1].scale3;
                }
            }
        }

    }
}
}
