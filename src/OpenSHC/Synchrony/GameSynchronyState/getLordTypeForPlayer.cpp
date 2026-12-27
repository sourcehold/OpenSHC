#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00486CA0
    // FUNCTION: STRONGHOLDCRUSADER 0x00486A70
    int GameSynchronyState::getLordTypeForPlayer(int playerID)
    {
        // For an AI slot the lord's look (Crusader or Saracen) is not taken from the AIC that
        // defines the rest of the character: it is hardcoded here, per AI type.
        if (DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] == -1) {
            switch (DAT_GameState.playerDataArray[playerID].aiType) {
            case AI::AIT_RAT:
            case AI::AIT_SNAKE:
            case AI::AIT_PIG:
            case AI::AIT_WOLF:
            case AI::AIT_RICHARD:
            case AI::AIT_FREDERICK:
            case AI::AIT_PHILIPP:
            case AI::AIT_SHERIFF:
            case AI::AIT_MARSHAL:
            case AI::AIT_ABBOT:
                return 0;
            default:
                return 1;
            }
        }
        return DAT_GameCore.selectedLordTypes[playerID];
    }

}
}
