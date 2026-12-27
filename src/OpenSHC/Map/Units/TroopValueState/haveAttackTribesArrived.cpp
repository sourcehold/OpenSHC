#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00518F30
        // FUNCTION: STRONGHOLDCRUSADER 0x00518BB0
        BOOLEnum TroopValueState::haveAttackTribesArrived(int attackID, int minArrivedPercentage)
        {
            int arrived = 0;
            int underway = 0;
            for (int tribeID = 1; tribeID < countof(DAT_TribesState.tribes); ++tribeID) {
                if (!DAT_TribesState.tribes[tribeID].tribeState || DAT_TribesState.tribes[tribeID].tribeState == 3
                    || DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_TribesState.tribes[tribeID].owner] != -1
                    || DAT_TribesState.tribes[tribeID].attackWave != attackID) {
                    continue;
                }
                int const arrivalStatus = DAT_TribesState.getTribeArrivalStatus(tribeID);
                if (arrivalStatus < 50) {
                    ++underway;
                } else {
                    ++arrived;
                }
            }
            int arrivedPercentage;
            if (arrived + underway == 0) {
                arrivedPercentage = 100;
            } else {
                arrivedPercentage = (arrived * 100) / (arrived + underway);
            }
            return arrivedPercentage >= minArrivedPercentage;
        }

    }
}
}
