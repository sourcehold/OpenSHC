#include "../Commands.func.hpp"

#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00484EC0
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00484EC0
    // FUNCTION: STRONGHOLDCRUSADER 0x004843F0
    void Commands::ReportResyncFinished()
    {
        DAT_GameSynchronyState.DAT_CommandSize = 0;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            return;
        }
        if ((DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_EXECUTE)
            && (DAT_GameSynchronyState.isHost)) {
#if defined(UNICODE) && (defined(OPENSHC_EXTREME) || !defined(OPENSHC_CJK))
            // The language versions of Crusader Extreme, and Crusader's Russian and Ukrainian ones, report an earlier
            // stage
            DAT_GameSynchronyState.resyncStagePerPlayer[DAT_GameSynchronyState.protocolInvokerPlayerID] = 1;
#else
            DAT_GameSynchronyState.resyncStagePerPlayer[DAT_GameSynchronyState.protocolInvokerPlayerID] = 2;
#endif
            DAT_GameSynchronyState.announcementReceiveTime = timeGetTime();
            DAT_GameSynchronyState.announcementReceivedBool = TRUE;
        }
    }

}
}
