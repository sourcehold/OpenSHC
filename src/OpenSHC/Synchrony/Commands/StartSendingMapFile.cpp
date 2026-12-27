#include "../Commands.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00485E40
    // FUNCTION: STRONGHOLDCRUSADER 0x00485C10
    void Commands::StartSendingMapFile()
    {
        DAT_GameSynchronyState.DAT_CommandSize = 1;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0,
                1, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        char hasMap;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&hasMap, 1,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        // the host notes who has the map (2) and who waits for it (1)
        if (DAT_GameSynchronyState.isHost) {
            if (hasMap) {
                DAT_GameSynchronyState.mapTransferStatePerPlayer[DAT_GameSynchronyState.protocolInvokerPlayerID] = 2;
            } else {
                DAT_GameSynchronyState.mapTransferStatePerPlayer[DAT_GameSynchronyState.protocolInvokerPlayerID] = 1;
            }
        }
        // once every player has a state, the dialog that sends the map opens
        for (int playerID = 1; playerID < countof(DAT_GameSynchronyState.mapTransferStatePerPlayer); ++playerID) {
            if (DAT_GameSynchronyState.mapTransferStatePerPlayer[playerID] == 0) {
                return;
            }
        }
        DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_SEND_MAP_TO, FALSE);
    }

}
}
