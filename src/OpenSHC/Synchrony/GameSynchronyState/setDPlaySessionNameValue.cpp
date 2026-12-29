#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/Global.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"
#include "OpenSHC/string-literals.hpp"
#include "OpenSHC/wstring-literals.hpp"

#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047DC40
    // FUNCTION: STRONGHOLDCRUSADER 0x0047DA70
    void GameSynchronyState::setDPlaySessionNameValue()
    {
        if (this->useTCPIP) {
            // L"Crusader"
            Global::PrintToDestination(this->DPLAYX_SessionName, u_Crusader_005a6f40);
            return;
        }
#ifdef UNICODE
        // "Stronghold-%s", the player's name already wide
        Global::PrintToDestination(
            this->DPLAYX_SessionName, TEXT(S_STRONGHOLD_S_005A6F30), DAT_UserTextHandlerState.getTextArrayPointer(0));
#else
        char sessionName[250];
        // "Stronghold-%s"
        OS::_sprintf(sessionName, s_Stronghold_s_005a6f30, DAT_UserTextHandlerState.getTextArrayPointer(0));
        DAT_WideCharMultiByteState.multiByteToWideCharacter(this->DPLAYX_SessionName, sessionName);
#endif
    }

}
}
