#include "../Commands.func.hpp"

#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00485500
    // FUNCTION: STRONGHOLDCRUSADER 0x004852D0
    void Commands::ShareAnnouncementWithHost()
    {
        DAT_GameSynchronyState.DAT_CommandSize = 0;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            return;
        }
        if ((DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_EXECUTE)
            && (DAT_GameSynchronyState.isHost)) {
            DAT_GameSynchronyState.announcementReceivedByPlayer[DAT_GameSynchronyState.protocolInvokerPlayerID] = 1;
            DAT_GameSynchronyState.announcementReceiveTime = timeGetTime();
            DAT_GameSynchronyState.announcementReceivedBool = TRUE;
        }
    }

}
}
