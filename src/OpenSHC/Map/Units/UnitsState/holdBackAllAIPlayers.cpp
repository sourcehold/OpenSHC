#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/UnitsStateConstants.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00538300
        // FUNCTION: STRONGHOLDCRUSADER 0x00537EE0
        void UnitsState::holdBackAllAIPlayers()
        {
            for (int i = 1; i < 9; ++i) {
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[i] == -1) {
                    DAT_GameState.playerDataArray[i].aiHoldBackTicks = AIHB_ALL_AI_PLAYERS_TICKS;
                }
            }
        }

    }
}
}
