#include "../BuildingAndStatusPanel.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0043E7E0
        // FUNCTION: STRONGHOLDCRUSADER 0x0043E5A0
        int BuildingAndStatusPanel::GetFearFactorDescriptionTextIndex()
        {
            // Picks a message number from the player's fear factor level (-5 .. 5).
            int const fearFactor
                = DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].fearFactorLevel;
            if (fearFactor <= -5) {
                return 14;
            }
            if (fearFactor <= -3) {
                return 15;
            }
            if (fearFactor <= -1) {
                return 16;
            }
            if (fearFactor >= 5) {
                return 19;
            }
            if (fearFactor >= 3) {
                return 18;
            }
            // 0 .. 2. The test is always true here, but it is what keeps MSVC from folding the
            // 17/18 pair above into a setge (the original loads 18 before the jge).
            if (fearFactor >= 0) {
                return 17;
            }
            return 17;
        }

    }
}
}
