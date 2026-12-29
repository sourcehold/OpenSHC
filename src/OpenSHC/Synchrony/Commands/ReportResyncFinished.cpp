#include "../Commands.func.hpp"

#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00484EC0
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00484EC0
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00484620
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
            DAT_GameSynchronyState.resyncStagePerPlayer[DAT_GameSynchronyState.protocolInvokerPlayerID] = 2;
            DAT_GameSynchronyState.announcementReceiveTime = timeGetTime();
            DAT_GameSynchronyState.announcementReceivedBool = TRUE;
        }
    }

}
}
