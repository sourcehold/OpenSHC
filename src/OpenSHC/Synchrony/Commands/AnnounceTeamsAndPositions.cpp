#include "../Commands.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADER 0x00480BE0
    void Commands::AnnounceTeamsAndPositions()
    {
        // three values of the sender's slot, whether the sender is the host, the nine teams and the eight positions
        DAT_GameSynchronyState.DAT_CommandSize = 33;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_GameSynchronyState.DAT_PlayerSlotArraySomeValue[DAT_GameSynchronyState.currentPlayerSlotID],
                sizeof(DAT_GameSynchronyState.DAT_PlayerSlotArraySomeValue[0]),
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_GameSynchronyState.currentAIArray[DAT_GameSynchronyState.currentPlayerSlotID],
                sizeof(DAT_GameSynchronyState.currentAIArray[0]), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_GameSynchronyState.aiVariationArray[DAT_GameSynchronyState.currentPlayerSlotID],
                sizeof(DAT_GameSynchronyState.aiVariationArray[0]), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.isHost,
                sizeof(DAT_GameSynchronyState.isHost), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(DAT_GameSynchronyState.DAT_PlayerGroupArray,
                sizeof(DAT_GameSynchronyState.DAT_PlayerGroupArray),
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(DAT_GameSynchronyState.playerPositionsArray,
                sizeof(DAT_GameSynchronyState.playerPositionsArray),
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE
            || DAT_GameSynchronyState.protocolInvokerPlayerID < 1
            || DAT_GameSynchronyState.protocolInvokerPlayerID > 8) {
            return;
        }
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
            &DAT_GameSynchronyState.DAT_PlayerSlotArraySomeValue[DAT_GameSynchronyState.protocolInvokerPlayerID],
            sizeof(DAT_GameSynchronyState.DAT_PlayerSlotArraySomeValue[0]),
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
            &DAT_GameSynchronyState.currentAIArray[DAT_GameSynchronyState.currentPlayerSlotID],
            sizeof(DAT_GameSynchronyState.currentAIArray[0]), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
            OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
            &DAT_GameSynchronyState.aiVariationArray[DAT_GameSynchronyState.currentPlayerSlotID],
            sizeof(DAT_GameSynchronyState.aiVariationArray[0]), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
            OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        BOOLEnum senderIsHost;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&senderIsHost, sizeof(senderIsHost),
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        char receivedGroups[9];
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(receivedGroups, sizeof(receivedGroups),
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(DAT_GameSynchronyState.playerPositionsArray,
            sizeof(DAT_GameSynchronyState.playerPositionsArray), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
            OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        // only the host's teams are taken over
        if (senderIsHost) {
            memcpy(DAT_GameSynchronyState.DAT_PlayerGroupArray, receivedGroups,
                sizeof(DAT_GameSynchronyState.DAT_PlayerGroupArray));
        }
    }

}
}
