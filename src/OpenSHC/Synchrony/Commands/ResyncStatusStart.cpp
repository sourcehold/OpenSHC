#include "../Commands.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004859C0
    // FUNCTION: STRONGHOLDCRUSADER 0x00485790
    void Commands::ResyncStatusStart()
    {
        DAT_GameSynchronyState.DAT_CommandSize = 14;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            for (int flag = 0; flag < countof(DAT_GameSynchronyState.sharedDesyncFlags); ++flag) {
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_GameSynchronyState.sharedDesyncFlags[flag], 1,
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            }
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        for (int flag = 0; flag < countof(DAT_GameSynchronyState.sharedDesyncFlags); ++flag) {
            byte readBuffer;
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&readBuffer, 1,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            DAT_GameSynchronyState.sharedDesyncFlags[flag] = readBuffer;
        }
        DAT_GameSynchronyState.syncStatus = 1;
    }

}
}
