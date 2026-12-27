#include "../ChooseNetworkServiceProvider.func.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047CC50
        // FUNCTION: STRONGHOLDCRUSADER 0x0047CA80
        void ChooseNetworkServiceProvider::MenuItemActionHandler_ChooseNetworkServiceProvider_ProviderScrollbar(
            int unused, int scrollbarEvent, int* minValue, int* maxValue, int* currentValue)
        {
            // four providers fit in the list
            switch (scrollbarEvent) {
            case 1:
                *minValue = 0;
                *maxValue = DAT_GameSynchronyState.scrollBarItemCount - 4;
                *currentValue = DAT_GameSynchronyState.scrollBarItemOffset;
                return;
            case 2:
            case 3:
                DAT_GameSynchronyState.scrollBarItemOffset = *currentValue;
                return;
            case 4:
                *currentValue = DAT_GameSynchronyState.scrollBarItemOffset;
                return;
            case 5:
                // Stores and returns here rather than through the shared store below, as the original does.
                if (DAT_GameSynchronyState.scrollBarItemOffset > 0) {
                    --DAT_GameSynchronyState.scrollBarItemOffset;
                    *currentValue = DAT_GameSynchronyState.scrollBarItemOffset;
                    return;
                }
                break;
            case 6:
                if (DAT_GameSynchronyState.scrollBarItemOffset < DAT_GameSynchronyState.scrollBarItemCount - 4) {
                    ++DAT_GameSynchronyState.scrollBarItemOffset;
                }
                break;
            default:
                return;
            }
            *currentValue = DAT_GameSynchronyState.scrollBarItemOffset;
        }

    }
}
}
