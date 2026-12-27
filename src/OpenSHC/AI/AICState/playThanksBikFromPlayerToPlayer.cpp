#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering/Bink/AIMessageQueue.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"
#include "OpenSHC/Globals/TIME_LastThanksBikPlaybackTime.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D0CD0
    // FUNCTION: STRONGHOLDCRUSADER 0x004D0A80
    void AICState::playThanksBikFromPlayerToPlayer(int playerID, int targetPlayerID)
    {
        if (DAT_UnitsState.getAliveLordForPlayer(playerID) == 0) {
            return;
        }

        int const aicIndex = DAT_GameState.playerDataArray[playerID].aiType - 1;
        DAT_GameState.playerDataArray[playerID].aiRequestDelay = this->aics[aicIndex].aiRequestDelay;

        if (targetPlayerID != DAT_GameSynchronyState.currentPlayerSlotID) {
            return;
        }
        if (DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].lordKilledByPlayerID != 0) {
            return;
        }

        DWORD now = timeGetTime();
        if (TIME_LastThanksBikPlaybackTime != 0 && now - TIME_LastThanksBikPlaybackTime < AMCD_THANKS_MS) {
            return;
        }

        TIME_LastThanksBikPlaybackTime = now;
        DAT_VideoBikQueue.playBikVideoFromPlayer(playerID, aicIndex, 15);
    }
}
}
