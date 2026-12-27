#include "../ChooseNetworkServiceProvider.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/Text/TextArrayIndexType.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00487310
        // FUNCTION: STRONGHOLDCRUSADER 0x00487200
        void ChooseNetworkServiceProvider::MenuItemActionHandler_ChooseNetworkServiceProvider_ProviderTableRows(int row)
        {
            if (DAT_GameSynchronyState.scrollBarItemOffset + row >= DAT_GameSynchronyState.scrollBarItemCount) {
                return;
            }
            DAT_GameSynchronyState.selectedProviderIndex = row;
            DAT_GameSynchronyState.setMenuTypeBasedOnDirectPlayGUID();
            // a sparse switch; the TCPIP arm comes first in the original's layout
            switch (DAT_GameCore.activeMenuTab.tabType) {
            case OpenSHC::UI::Enums::BASMTT_GRANARY_OR_MPMENU_TCPIP:
                DAT_UserTextHandlerState.resetToTextIndex(OpenSHC::Text::TAIT_FIVE__NUMERIC_DOT);
                break;
            case OpenSHC::UI::Enums::BASMTT_BARRACKS_OR_MPMENU_MODEM:
                DAT_UserTextHandlerState.resetToTextIndex(OpenSHC::Text::TAIT_SEVEN__NUMERIC_ONLY);
                break;
            }
        }

    }
}
}
