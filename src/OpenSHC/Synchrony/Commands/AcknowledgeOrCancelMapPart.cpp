#include "../Commands.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004860B0
    // FUNCTION: STRONGHOLDCRUSADER 0x00485E80
    void Commands::AcknowledgeOrCancelMapPart()
    {
        DAT_GameSynchronyState.DAT_CommandSize = 1;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0,
                1, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        char readBuffer;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&readBuffer, 1,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        if (!DAT_GameSynchronyState.isHost) {
            return;
        }
        DAT_GameSynchronyState.mapSendRequestStatePerPlayer[DAT_GameSynchronyState.protocolInvokerPlayerID] = 2;
        if (readBuffer == 1
            && DAT_GameSynchronyState.mapSendingFileHandles[DAT_GameSynchronyState.protocolInvokerPlayerID] != NULL) {
            DAT_GameSynchronyState.mapSendingByteBufferAddress[DAT_GameSynchronyState.protocolInvokerPlayerID]
                = DAT_GameSynchronyState.mapSendingFileSize;
        }
    }

}
}
