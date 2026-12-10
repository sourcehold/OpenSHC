#include "../Commands.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADER 0x00480680
    void Commands::AnnounceGameVersion()
    {
        DAT_GameSynchronyState::instance.DAT_CommandSize = 4;
        DAT_GameSynchronyState::instance.DAT_GameCommandArray[DAT_GameSynchronyState::instance.DAT_CurrentGameCommandID]
            .time = 0;
        if (DAT_GameSynchronyState::instance.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState::instance.DAT_GameCommandParam0 = 2752588;
            MACRO_CALL_MEMBER(OpenSHC::Synchrony::GameSynchronyState_Func::serializeOrDeserializeCommandParameter,
                DAT_GameSynchronyState::ptr)(&DAT_GameSynchronyState::instance.DAT_GameCommandParam0, 4,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState::instance.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            return;
        }
        if (DAT_GameSynchronyState::instance.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        MACRO_CALL_MEMBER(OpenSHC::Synchrony::GameSynchronyState_Func::serializeOrDeserializeCommandParameter,
            DAT_GameSynchronyState::ptr)(&DAT_GameSynchronyState::instance.DAT_GameCommandParam0, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        if (DAT_GameSynchronyState::instance.protocolInvokerPlayerID >= 1
            && DAT_GameSynchronyState::instance.protocolInvokerPlayerID <= 8) {
            DAT_GameSynchronyState::instance
                .DAT_MultiplayerGameVersions[DAT_GameSynchronyState::instance.protocolInvokerPlayerID]
                = DAT_GameSynchronyState::instance.DAT_GameCommandParam0;
        }
    }

}
}
