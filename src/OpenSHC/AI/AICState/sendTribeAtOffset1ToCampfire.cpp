#include "../AICState.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D2C20
    // FUNCTION: STRONGHOLDCRUSADER 0x004D2870
    void AICState::sendTribeAtOffset1ToCampfire(int playerID)
    {
        int const tribeID = DAT_GameState.playerDataArray[playerID].aiTribeIDs[1];
        if (tribeID <= 0)
            return;
        if (DAT_TribesState.tribes[tribeID].uid != DAT_GameState.playerDataArray[playerID].aiTribeUIDs[1])
            return;
        this->sendUnitsToCampfire(tribeID, playerID);
    }
}
}
