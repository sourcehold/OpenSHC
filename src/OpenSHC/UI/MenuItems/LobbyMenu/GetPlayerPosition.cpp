#include "../LobbyMenu.func.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042AC90
        // FUNCTION: STRONGHOLDCRUSADER 0x0042AC60
        int LobbyMenu::GetPlayerPosition(int playerID)
        {
            for (int position = 0; position < 8; ++position) {
                if (DAT_GameSynchronyState.playerPositionsArray[position] + 1 == playerID) {
                    return position + 1;
                }
            }
            return 0;
        }

    }
}
}
