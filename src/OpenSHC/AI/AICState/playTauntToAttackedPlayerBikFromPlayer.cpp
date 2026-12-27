#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering/Bink/AIMessageQueue.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D0A10
    // FUNCTION: STRONGHOLDCRUSADER 0x004D07C0
    void AICState::playTauntToAttackedPlayerBikFromPlayer(int playerID)
    {
        if (DAT_UnitsState.getAliveLordForPlayer(playerID) == 0) {
            return;
        }

        int bik = 0;
        int const aicIndex = DAT_GameState.playerDataArray[playerID].aiType - 1;
        if (DAT_GameState.mapAndTime.playerTeams[playerID]
            == DAT_GameState.mapAndTime.playerTeams[DAT_GameSynchronyState.currentPlayerSlotID]) {
            bik = 23;
        }

        if (DAT_GameState.playerDataArray[playerID].attackedPlayerID != DAT_GameSynchronyState.currentPlayerSlotID) {
            return;
        }

        if (bik == 0) {
            bik = (SEC_RNG.currentNumber2 & 3) + 1;
        }

        DAT_VideoBikQueue.playBikVideoFromPlayer(playerID, aicIndex, bik);
    }
}
}
