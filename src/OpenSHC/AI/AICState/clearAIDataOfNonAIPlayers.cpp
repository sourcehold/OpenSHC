#include "../AICState.func.hpp"

#include "OpenSHC/OS.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CAEC0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CAC70
    void AICState::clearAIDataOfNonAIPlayers()
    {
        for (int i = 0; i < countof(DAT_GameSynchronyState.currentPlayerFullIDArray); i++) {
            if (DAT_GameSynchronyState.currentPlayerFullIDArray[i] != -1
                || DAT_GameSynchronyState.currentAIArray[i] == 0)
                OpenSHC::OS::_memset(&DAT_GameState.playerDataArray[i].aiFarmIndex, 0,
                    offsetof(Game::Player::PlayerData, monkTribeID) - offsetof(Game::Player::PlayerData, aiFarmIndex));
        }
    }

}
}
