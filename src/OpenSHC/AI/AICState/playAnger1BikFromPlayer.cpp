#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering/Bink/AIMessageQueue.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00eb0af0.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D0A80
    // FUNCTION: STRONGHOLDCRUSADER 0x004D0830
    void AICState::playAnger1BikFromPlayer(int playerID)
    {
        if (DAT_UnitsState.getAliveLordForPlayer(playerID) == 0) {
            return;
        }

        int const aicIndex = DAT_GameState.playerDataArray[playerID].aiType - 1;
        if (DAT_GameState.mapAndTime.playerTeams[playerID]
            == DAT_GameState.mapAndTime.playerTeams[DAT_GameSynchronyState.currentPlayerSlotID]) {
            return;
        }
        if (DAT_GameState.playerDataArray[playerID].attackedPlayerID != DAT_GameSynchronyState.currentPlayerSlotID) {
            return;
        }

        DWORD now = timeGetTime();
        if (INT_ARRAY_00eb0af0[playerID] != 0 && now - INT_ARRAY_00eb0af0[playerID] < AMCD_ANGER1_MS) {
            return;
        }

        INT_ARRAY_00eb0af0[playerID] = now;
        DAT_VideoBikQueue.playBikVideoFromPlayer(playerID, aicIndex, 5);
    }
}
}
