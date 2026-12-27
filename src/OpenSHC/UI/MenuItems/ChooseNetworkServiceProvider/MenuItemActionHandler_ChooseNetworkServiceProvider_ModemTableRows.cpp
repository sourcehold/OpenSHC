#include "../ChooseNetworkServiceProvider.func.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {
        namespace ChooseNetworkServiceProvider {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047D2B0
            // FUNCTION: STRONGHOLDCRUSADER 0x0047D0E0
            void MenuItemActionHandler_ChooseNetworkServiceProvider_ModemTableRows(int row)
            {
                if (DAT_GameSynchronyState.modemScrollBarOffset + row < DAT_GameSynchronyState.modemScrollbarCount) {
                    DAT_GameSynchronyState.modemScrollbarIndex = row;
                }
            }

        }
    }
}
}
