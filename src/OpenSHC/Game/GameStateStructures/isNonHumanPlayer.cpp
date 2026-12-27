#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004565E0
    // FUNCTION: STRONGHOLDCRUSADER 0x004563B0
    BOOLEnum GameStateStructures::isNonHumanPlayer(int playerID)
    {
        return DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] == -1;
    }

}
}
