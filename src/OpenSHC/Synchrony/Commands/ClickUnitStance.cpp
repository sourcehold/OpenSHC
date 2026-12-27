#include "../Commands.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004849E0
    // FUNCTION: STRONGHOLDCRUSADER 0x004847B0
    void Commands::ClickUnitStance()
    {
        DAT_GameSynchronyState.DAT_CommandSize = 3;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0,
                2, OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam1,
                1, OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        int readBuffer;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&readBuffer, 2,
            OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.DAT_GameCommandParam0 = (short)readBuffer;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&readBuffer, 1,
            OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.DAT_GameCommandParam1 = (OpenSHC::Map::Units::Behavior::UnitStanceEnum)(char)readBuffer;
        DAT_TribesState.setUnitStance(DAT_GameSynchronyState.DAT_GameCommandParam0,
            (OpenSHC::Map::Units::Behavior::UnitStanceEnum)(DAT_GameSynchronyState.DAT_GameCommandParam1));
    }

}
}
