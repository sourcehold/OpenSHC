#include "../Commands.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/DisplayElements.func.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"
#include "OpenSHC/UI/Enums/DisplayElementID.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0048FD30
    // FUNCTION: STRONGHOLDCRUSADER 0x0048FC20
    void Commands::ResyncStartCS_CS_Sub()
    {
        DAT_GameSynchronyState.DAT_CommandSize = 8;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time += 30;
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        DAT_GameSynchronyState.syncStatus = 10;
        DAT_GameSynchronyState.recomputeHashesAndSendResync(1);
        DAT_GameSynchronyState.resyncStartTime = timeGetTime();
        DAT_GameSynchronyState.currentPacketTotalSize = 0;
        DAT_GameSynchronyState.connectionInfoExpanded = FALSE;
        OpenSHC::UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(
            OpenSHC::UI::Enums::DEID_CONNECTION_LOST_RESYNC, 1);
        DAT_GameSynchronyState.syncCheckStartTime = DAT_GameSynchronyState.resyncStartTime;
        DAT_GameSynchronyState.announcementReceiveTime = DAT_GameSynchronyState.resyncStartTime;
        DAT_GameSynchronyState.announcementReceivedBool = FALSE;
    }

}
}
