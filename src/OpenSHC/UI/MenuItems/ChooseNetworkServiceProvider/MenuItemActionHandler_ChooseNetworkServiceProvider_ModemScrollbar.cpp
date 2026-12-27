#include "../ChooseNetworkServiceProvider.func.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047D240
        // FUNCTION: STRONGHOLDCRUSADER 0x0047D070
        void ChooseNetworkServiceProvider::MenuItemActionHandler_ChooseNetworkServiceProvider_ModemScrollbar(
            int unused, int scrollbarEvent, int* minValue, int* maxValue, int* currentValue)
        {
            // four modems fit in the list
            switch (scrollbarEvent) {
            case 1:
                *minValue = 0;
                *maxValue = DAT_GameSynchronyState.modemScrollbarCount - 4;
                *currentValue = DAT_GameSynchronyState.modemScrollBarOffset;
                return;
            case 2:
            case 3:
                DAT_GameSynchronyState.modemScrollBarOffset = *currentValue;
                return;
            case 4:
                *currentValue = DAT_GameSynchronyState.modemScrollBarOffset;
                *maxValue = DAT_GameSynchronyState.modemScrollbarCount - 4;
            }
        }

    }
}
}
