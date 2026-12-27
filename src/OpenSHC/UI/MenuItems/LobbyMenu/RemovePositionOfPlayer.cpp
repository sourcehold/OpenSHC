#include "../LobbyMenu.func.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004285F0
        // FUNCTION: STRONGHOLDCRUSADER 0x004285C0
        void LobbyMenu::RemovePositionOfPlayer(int playerID)
        {
            for (int position = 0; position < 8; ++position) {
                if ((char)DAT_GameSynchronyState.playerPositionsArray[position] + 1 == playerID) {
                    DAT_GameSynchronyState.playerPositionsArray[position] = 246;
                }
            }
        }

    }
}
}
