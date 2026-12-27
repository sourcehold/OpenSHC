#include "../Commands.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00485910
    // FUNCTION: STRONGHOLDCRUSADER 0x004856E0
    void Commands::ShareGameStatePartialHashes()
    {
        DAT_GameSynchronyState.DAT_CommandSize = 48;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            for (int domain = 0; domain < countof(DAT_GameSynchronyState.HASH_PartialHashPerPlayer.player[0].domain);
                ++domain) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_GameSynchronyState.HASH_PartialHashPerPlayer.player[DAT_GameSynchronyState.currentPlayerSlotID]
                        .domain[domain],
                    4, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            }
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        for (int domain = 0; domain < countof(DAT_GameSynchronyState.HASH_PartialHashPerPlayer.player[0].domain);
            ++domain) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_GameSynchronyState.HASH_PartialHashPerPlayer.player[DAT_GameSynchronyState.protocolInvokerPlayerID]
                    .domain[domain],
                4, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        }
        DAT_GameSynchronyState.partialHashesReceived[DAT_GameSynchronyState.protocolInvokerPlayerID] = 1;
    }

}
}
