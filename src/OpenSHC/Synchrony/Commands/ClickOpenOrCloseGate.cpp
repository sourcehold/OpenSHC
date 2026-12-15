#include "../Commands.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MenuItems/BuildingAndStatusMenu.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADER 0x00482BB0
    void Commands::ClickOpenOrCloseGate()
    {
        DAT_GameSynchronyState::instance.DAT_CommandSize = 7;
        if (DAT_GameSynchronyState::instance.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            MACRO_CALL_MEMBER(OpenSHC::Synchrony::GameSynchronyState_Func::serializeOrDeserializeCommandParameter,
                DAT_GameSynchronyState::ptr)(&DAT_GameSynchronyState::instance.DAT_GameCommandParam0, 2,
                OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            MACRO_CALL_MEMBER(OpenSHC::Synchrony::GameSynchronyState_Func::serializeOrDeserializeCommandParameter,
                DAT_GameSynchronyState::ptr)(&DAT_GameSynchronyState::instance.DAT_GameCommandParam1, 1,
                OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            MACRO_CALL_MEMBER(OpenSHC::Synchrony::GameSynchronyState_Func::serializeOrDeserializeCommandParameter,
                DAT_GameSynchronyState::ptr)(&DAT_GameSynchronyState::instance.DAT_GameCommandParam2, 4,
                OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            return;
        }
        if (DAT_GameSynchronyState::instance.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        DAT_GameSynchronyState::instance.DAT_GameCommandParam0 = 0;
        MACRO_CALL_MEMBER(OpenSHC::Synchrony::GameSynchronyState_Func::serializeOrDeserializeCommandParameter,
            DAT_GameSynchronyState::ptr)(&DAT_GameSynchronyState::instance.DAT_GameCommandParam0, 2,
            OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState::instance.DAT_GameCommandParam1 = 0;
        MACRO_CALL_MEMBER(OpenSHC::Synchrony::GameSynchronyState_Func::serializeOrDeserializeCommandParameter,
            DAT_GameSynchronyState::ptr)(&DAT_GameSynchronyState::instance.DAT_GameCommandParam1, 1,
            OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        MACRO_CALL_MEMBER(OpenSHC::Synchrony::GameSynchronyState_Func::serializeOrDeserializeCommandParameter,
            DAT_GameSynchronyState::ptr)(&DAT_GameSynchronyState::instance.DAT_GameCommandParam2, 4,
            OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        MACRO_CALL(OpenSHC::UI::MenuItems::BuildingAndStatusMenu_Func::ActionGateOpenOrClose)(
            DAT_GameSynchronyState::instance.protocolInvokerPlayerID,
            DAT_GameSynchronyState::instance.DAT_GameCommandParam0,
            (OpenSHC::Map::Buildings::Enums::GateCommand)DAT_GameSynchronyState::instance.DAT_GameCommandParam1,
            DAT_GameSynchronyState::instance.DAT_GameCommandParam2);
    }

}
}
