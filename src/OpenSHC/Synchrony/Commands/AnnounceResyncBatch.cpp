#include "../Commands.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0048B280
    // FUNCTION: STRONGHOLDCRUSADER 0x0048B170
    void Commands::AnnounceResyncBatch()
    {
        DAT_GameSynchronyState.DAT_CommandSize = 8;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_GameSynchronyState.currentPacketTotalSize, 4, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_GameSynchronyState.resyncTransferTotalSize, 4, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            for (int player = 0; player < countof(DAT_GameSynchronyState.syncRelatedStatusArray); ++player) {
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[player] == -1
                    || DAT_GameSynchronyState.isLeavingGame[player] != 0) {
                    DAT_GameSynchronyState.syncRelatedStatusArray[player] = 1;
                } else {
                    DAT_GameSynchronyState.syncRelatedStatusArray[player] = 0;
                }
            }
            DAT_GameSynchronyState.announcementReceiveTime = timeGetTime();
            DAT_GameSynchronyState.announcementReceivedBool = FALSE;
            DAT_GameSynchronyState.syncRelatedStatusArray[DAT_GameSynchronyState.currentPlayerSlotID] = 1;
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_ACKNOWLEDGE_RESYNC_BATCH);
        if (!DAT_GameSynchronyState.isHost) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_GameSynchronyState.currentPacketTotalSize, 4, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_GameSynchronyState.resyncTransferTotalSize, 4, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        }
    }

}
}
