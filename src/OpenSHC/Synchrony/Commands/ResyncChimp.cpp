#include "../Commands.func.hpp"

#include "OpenSHC/Synchrony.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0048A1F0
    // FUNCTION: STRONGHOLDCRUSADER 0x0048A0E0
    void Commands::ResyncChimp()
    {
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        DAT_GameSynchronyState.DAT_CommandSize = 1172;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            // the unit goes out unselected
            int const wasSelected = DAT_UnitsState.units[DAT_GameSynchronyState.DAT_GameCommandParam0].isSelected;
            DAT_UnitsState.units[DAT_GameSynchronyState.DAT_GameCommandParam0].isSelected = 0;
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0,
                4, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_UnitsState.units[DAT_GameSynchronyState.DAT_GameCommandParam0], sizeof(DAT_UnitsState.units[0]),
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_UnitsState.units[DAT_GameSynchronyState.DAT_GameCommandParam0].isSelected = wasSelected;
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE
            || DAT_GameSynchronyState.isHost) {
            return;
        }
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        int const unitID = DAT_GameSynchronyState.DAT_GameCommandParam0;
        // the received unit keeps this machine's selection
        int const wasSelected = DAT_UnitsState.units[DAT_GameSynchronyState.DAT_GameCommandParam0].isSelected;
        DAT_UnitsState.units[DAT_GameSynchronyState.DAT_GameCommandParam0].isSelected = 0;
        OpenSHC::Synchrony::Commands::MemCopyFromParameter(
            (char*)&DAT_UnitsState.units[unitID], sizeof(DAT_UnitsState.units[0]), unitID);
        DAT_UnitsState.units[DAT_GameSynchronyState.DAT_GameCommandParam0].isSelected = wasSelected;
    }

}
}
