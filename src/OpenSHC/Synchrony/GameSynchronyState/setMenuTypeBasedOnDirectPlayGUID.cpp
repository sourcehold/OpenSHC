#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/GUID_DPSPGUID_IPX.hpp"
#include "OpenSHC/Globals/GUID_DPSPGUID_MODEM.hpp"
#include "OpenSHC/Globals/GUID_DPSPGUID_TCPIP.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047D6D0
    // FUNCTION: STRONGHOLDCRUSADER 0x0047D500
    void GameSynchronyState::setMenuTypeBasedOnDirectPlayGUID()
    {
        GUID provider;
        this->getGUIDForSelectedProvider(&provider);
        if (OS::isEqualGUID(&provider, &GUID_DPSPGUID_MODEM)) {
            DAT_GameCore.activeMenuTab.tabType = UI::Enums::BASMTT_BARRACKS_OR_MPMENU_MODEM;
        } else if (OS::isEqualGUID(&provider, &GUID_DPSPGUID_TCPIP)) {
            DAT_GameCore.activeMenuTab.tabType = UI::Enums::BASMTT_GRANARY_OR_MPMENU_TCPIP;
        } else if (OS::isEqualGUID(&provider, &GUID_DPSPGUID_IPX)) {
            DAT_GameCore.activeMenuTab.tabType = UI::Enums::BASMTT_INN_OR_MPMMENU_UNK;
        } else {
            DAT_GameCore.activeMenuTab.tabType = UI::Enums::BASMTT_KEEP_OR_MPMENU_IPX;
        }
    }

}
}
