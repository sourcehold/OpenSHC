#include "../FindingNetworkSessions.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace FindingNetworkSessions {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0048C080
            // FUNCTION: STRONGHOLDCRUSADER 0x0048BF70
            void MenuItemActionHandler_FindingNetworkSessions_EnumerateDPlaySessions(int param_1)
            {
                DAT_GameSynchronyState.restartDPlaySessionEnumeration(param_1);
            }

        }
    }
}
}
