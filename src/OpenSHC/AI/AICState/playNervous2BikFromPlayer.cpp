#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering/Bink/AIMessageQueue.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D0D60
    // FUNCTION: STRONGHOLDCRUSADER 0x004D0B10
    void AICState::playNervous2BikFromPlayer(int playerID)
    {
        if (DAT_UnitsState.getAliveLordForPlayer(playerID) == 0) {
            return;
        }
        if (DAT_GameState.playerDataArray[playerID].nervousBikCountdown != 0) {
            return;
        }

        // read through a reference so the load and the decrement stay above the countdown store, as in the
        // original; a plain copy is forward-substituted into the call and sunk past the team check
        int const& aiTypeRef = DAT_GameState.playerDataArray[playerID].aiType;
        int aicIndex = aiTypeRef - 1;
        int currentPlayerID = DAT_GameSynchronyState.currentPlayerSlotID;
        DAT_GameState.playerDataArray[playerID].nervousBikCountdown = AMCD_NERVOUS2;
        if (DAT_GameState.mapAndTime.playerTeams[playerID] == DAT_GameState.mapAndTime.playerTeams[currentPlayerID]) {
            return;
        }

        DAT_VideoBikQueue.playBikVideoFromPlayer(playerID, aicIndex, 9);
    }
}
}
