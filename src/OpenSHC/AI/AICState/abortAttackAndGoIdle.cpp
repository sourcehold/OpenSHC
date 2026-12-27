#include "../AICState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D4990
    // FUNCTION: STRONGHOLDCRUSADER 0x004D45E0
    void AICState::abortAttackAndGoIdle(int playerID)
    {
        DAT_BuildingsState.removeSiegeBuildings(DAT_GameState.playerDataArray[playerID].currentAttackWave, playerID);
        this->disbandAIPlayerSiegeUnits(playerID);
        this->addEngineersToTribe(playerID);
        this->aiReassignTunnelersToTribe(playerID);
        DAT_GameState.playerDataArray[playerID].aiPlayerState = 0;
    }

}
}
