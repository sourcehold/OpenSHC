#include "../FindingNetworkSessions.func.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace FindingNetworkSessions {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047D5C0
            // FUNCTION: STRONGHOLDCRUSADER 0x0047D3F0
            void MenuItemActionHandler_FindingNetworkSessions_TableRows(int row)
            {
                if (DAT_GameSynchronyState.scrollBarItemOffset + row < DAT_GameSynchronyState.DPLAY_SessionsCount) {
                    DAT_GameSynchronyState.scrollBarIndex = row;
                }
            }

        }
    }
}
}
