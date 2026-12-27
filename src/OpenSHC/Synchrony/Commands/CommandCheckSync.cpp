#include "../Commands.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Synchrony {
    namespace Commands {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00480CE0
        // FUNCTION: STRONGHOLDCRUSADER 0x00480B10
        void __cdecl CommandCheckSync()
        {
            DAT_GameSynchronyState.DAT_CommandSize = 10;
            DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;

            // Sending serializes the local player's lag indicator, hash total and match time;
            // executing deserializes the same three values for the player who sent the command.
            // Early returns with the player index held in a const local measured 51% instead of 100%, keep the
            // if/else-if.
            if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_GameSynchronyState.DAT_LagIndicatorPerPlayer[DAT_GameSynchronyState.currentPlayerSlotID],
                    sizeof(
                        DAT_GameSynchronyState.DAT_LagIndicatorPerPlayer[DAT_GameSynchronyState.currentPlayerSlotID]),
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_GameSynchronyState.HASH_HashTotal[DAT_GameSynchronyState.currentPlayerSlotID],
                    sizeof(DAT_GameSynchronyState.HASH_HashTotal[DAT_GameSynchronyState.currentPlayerSlotID]),
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_GameSynchronyState.DAT_PlayerMatchTimes[DAT_GameSynchronyState.currentPlayerSlotID],
                    sizeof(DAT_GameSynchronyState.DAT_PlayerMatchTimes[DAT_GameSynchronyState.currentPlayerSlotID]),
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            } else if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_EXECUTE) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_GameSynchronyState.DAT_LagIndicatorPerPlayer[DAT_GameSynchronyState.protocolInvokerPlayerID],
                    sizeof(DAT_GameSynchronyState
                            .DAT_LagIndicatorPerPlayer[DAT_GameSynchronyState.protocolInvokerPlayerID]),
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_GameSynchronyState.HASH_HashTotal[DAT_GameSynchronyState.protocolInvokerPlayerID],
                    sizeof(DAT_GameSynchronyState.HASH_HashTotal[DAT_GameSynchronyState.protocolInvokerPlayerID]),
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_GameSynchronyState.DAT_PlayerMatchTimes[DAT_GameSynchronyState.protocolInvokerPlayerID],
                    sizeof(DAT_GameSynchronyState.DAT_PlayerMatchTimes[DAT_GameSynchronyState.protocolInvokerPlayerID]),
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            }
        }

    } // namespace Commands
} // namespace Synchrony
} // namespace OpenSHC
