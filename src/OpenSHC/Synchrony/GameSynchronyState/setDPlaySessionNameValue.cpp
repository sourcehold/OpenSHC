#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/Global.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"
#include "OpenSHC/string-macros.hpp"
#include "OpenSHC/wstring-macros.hpp"

#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADER 0x0047DA70
    void GameSynchronyState::setDPlaySessionNameValue()
    {
        if (this->useTCPIP) {
            // L"Crusader"
            Global::PrintToDestination(this->DPLAYX_SessionName, U_CRUSADER_005A6F40);
            return;
        }
#ifdef UNICODE
        // "Crusader-%s", the player's name already wide
        Global::PrintToDestination(
            this->DPLAYX_SessionName, TEXT(S_CRUSADER_S_005A8680), DAT_UserTextHandlerState.getTextArrayPointer(0));
#else
        char sessionName[250];
        // "Stronghold-%s"
        OS::_sprintf(sessionName, S_STRONGHOLD_S_005A6F30, DAT_UserTextHandlerState.getTextArrayPointer(0));
        DAT_WideCharMultiByteState.multiByteToWideCharacter(this->DPLAYX_SessionName, sessionName);
#endif
    }

}
}
