#include "../Commands.func.hpp"

#include "OpenSHC/Synchrony.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0048A460
    // FUNCTION: STRONGHOLDCRUSADER 0x0048A350
    void Commands::SendResyncTribe()
    {
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        DAT_GameSynchronyState.DAT_CommandSize = 4 + sizeof(DAT_TribesState.tribes[0]);
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            // the tribe goes out with its time cleared
            int const savedTime
                = DAT_TribesState.tribes[DAT_GameSynchronyState.DAT_GameCommandParam0].reservedUntilTick;
            DAT_TribesState.tribes[DAT_GameSynchronyState.DAT_GameCommandParam0].reservedUntilTick = 0;
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0,
                4, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TribesState.tribes[DAT_GameSynchronyState.DAT_GameCommandParam0],
                sizeof(DAT_TribesState.tribes[0]), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_TribesState.tribes[DAT_GameSynchronyState.DAT_GameCommandParam0].reservedUntilTick = savedTime;
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE
            || DAT_GameSynchronyState.isHost) {
            return;
        }
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        int const tribeID = DAT_GameSynchronyState.DAT_GameCommandParam0;
        // the received tribe keeps this machine's time
        int const savedTime = DAT_TribesState.tribes[DAT_GameSynchronyState.DAT_GameCommandParam0].reservedUntilTick;
        DAT_TribesState.tribes[DAT_GameSynchronyState.DAT_GameCommandParam0].reservedUntilTick = 0;
        OpenSHC::Synchrony::Commands::MemCopyFromParameter(
            (char*)&DAT_TribesState.tribes[tribeID], sizeof(DAT_TribesState.tribes[0]), tribeID);
        DAT_TribesState.tribes[DAT_GameSynchronyState.DAT_GameCommandParam0].reservedUntilTick = savedTime;
    }

}
}
