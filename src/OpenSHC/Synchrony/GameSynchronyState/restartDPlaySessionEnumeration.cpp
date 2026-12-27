#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Synchrony.func.hpp"
#include "OpenSHC/DirectPlay/EnumSessionsFlagsEnum.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/GUID_APP.hpp"
#include "OpenSHC/Globals/GUID_NULL.hpp"
#include "OpenSHC/Globals/TIME_EnumerateSessionsMoment.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004874A0
    // FUNCTION: STRONGHOLDCRUSADER 0x00487390
    void GameSynchronyState::restartDPlaySessionEnumeration(BOOLEnum respectTimeout)
    {
        DWORD const now = timeGetTime();
        GUID selectedSession = GUID_NULL;
        this->fetchSessionGUID(&selectedSession);
        // With respectTimeout, the sessions are enumerated again at most every 3 seconds. It is compared with TRUE,
        // as in the original: a plain truth test changes the code.
        if (this->isEnumeratingSessions
            || (respectTimeout == TRUE && (int)(now - TIME_EnumerateSessionsMoment) < 3000)) {
            return;
        }
        this->clearSessionsList();
        DPSESSIONDESC2 description;
        OS::_memset(&description, 0, sizeof(description));
        description.dwSize = sizeof(description);
        description.guidApplication = GUID_APP;
        this->isEnumeratingSessions = true;
        // The original checks the DirectPlay interface of the global instance here.
        if (DAT_GameSynchronyState.DPLAYX_4A != NULL) {
            this->DPLAYX_4A->EnumSessions(&description, 0, Synchrony::EnumSessionsCallback_addSession_async, NULL,
                DirectPlay::ESFE_RETURN_STATUS | DirectPlay::ESFE_ASYNC_ENUMERATION | DirectPlay::ESFE_AVAILABLE);
        }
        this->isEnumeratingSessions = false;
        this->resolveEqualEntries(&selectedSession);
        TIME_EnumerateSessionsMoment = timeGetTime();
    }

}
}
