#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/OS.func.hpp"

#include "OpenSHC/Globals/GUID_APP.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047DFD0
    // FUNCTION: STRONGHOLDCRUSADER 0x0047DE00
    void GameSynchronyState::setSessionDescription()
    {
        if (!this->isHost) {
            return;
        }
        DPSESSIONDESC2 description;
        OS::_memset(&description, 0, sizeof(description));
        description.dwSize = sizeof(description);
        description.dwFlags = DPSESSION_OPTIMIZELATENCY | DPSESSION_DIRECTPLAYPROTOCOL | DPSESSION_KEEPALIVE
            | DPSESSION_JOINDISABLED | DPSESSION_MIGRATEHOST | DPSESSION_NEWPLAYERSDISABLED;
        description.guidApplication = GUID_APP;
        description.dwMaxPlayers = 8;
        this->setDPlaySessionNameValue();
        description.lpszSessionName = this->DPLAYX_SessionName;
        this->DPLAYX_4A->SetSessionDesc(&description, 0);
    }

}
}
