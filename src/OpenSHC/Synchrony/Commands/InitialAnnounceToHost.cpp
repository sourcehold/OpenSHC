#include "../Commands.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004894D0
    // FUNCTION: STRONGHOLDCRUSADER 0x004893C0
    void Commands::InitialAnnounceToHost()
    {
        DAT_GameSynchronyState.DAT_CommandSize = 0;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            return;
        }
        if ((DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_EXECUTE)
            && (DAT_GameSynchronyState.isHost)) {
            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_MULTIPLAYER_ANNOUNCE_HOST);
        }
    }

}
}
