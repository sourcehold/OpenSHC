#include "../FindingNetworkSessions.func.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace FindingNetworkSessions {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047D500
            // FUNCTION: STRONGHOLDCRUSADER 0x0047D330
            void MenuItemActionHandler_FindingNetworkSessions_Scrollbar(
                int unused, int scrollbarEvent, int* minValue, int* maxValue, int* currentValue)
            {
                // ten sessions fit in the list
                switch (scrollbarEvent) {
                case 1:
                    *minValue = 0;
                    *maxValue = DAT_GameSynchronyState.DPLAY_SessionsCount - 10;
                    *currentValue = DAT_GameSynchronyState.scrollBarItemOffset;
                    return;
                case 2:
                case 3:
                    DAT_GameSynchronyState.scrollBarItemOffset = *currentValue;
                    return;
                case 4:
                    *currentValue = DAT_GameSynchronyState.scrollBarItemOffset;
                    *maxValue = DAT_GameSynchronyState.DPLAY_SessionsCount - 10;
                    return;
                case 5:
                    if (DAT_GameSynchronyState.scrollBarItemOffset > 0) {
                        --DAT_GameSynchronyState.scrollBarItemOffset;
                    }
                    *currentValue = DAT_GameSynchronyState.scrollBarItemOffset;
                    return;
                case 6:
                    if (DAT_GameSynchronyState.scrollBarItemOffset < DAT_GameSynchronyState.DPLAY_SessionsCount - 10) {
                        ++DAT_GameSynchronyState.scrollBarItemOffset;
                    }
                    *currentValue = DAT_GameSynchronyState.scrollBarItemOffset;
                    return;
                }
            }

        }
    }
}
}
