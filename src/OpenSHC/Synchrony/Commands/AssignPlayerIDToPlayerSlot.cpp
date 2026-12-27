#include "../Commands.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00489520
    // FUNCTION: STRONGHOLDCRUSADER 0x00489410
    void Commands::AssignPlayerIDToPlayerSlot()
    {
        DAT_GameSynchronyState.DAT_CommandSize = 4;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        DAT_GameSynchronyState.DAT_PlayerIDReceiver = DAT_GameSynchronyState.DPLAYX_ReceivedPlayerID;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_GameSynchronyState.protocolInvokerPlayerID, 4, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.currentPlayerSlotID, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        int const lordIcon = DAT_GameCore.lordIcon;
        DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_GameSynchronyState.currentPlayerSlotID]
            = DAT_GameSynchronyState.DPLAYX_PlayerHandle;
        if (lordIcon >= 2) {
            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_SHARE_AIV_HASH);
        }
        // the chosen lord's face goes into the player's own face slot
        OpenSHC::OS::_memcpy(
            DAT_TextureRenderCoreObject.bitmapsFaces_0x94 + (DAT_GameSynchronyState.currentPlayerSlotID + 19) * 66 * 64,
            DAT_TextureRenderCoreObject.bitmapsFaces_0x94 + (DAT_GameCore.lordIcon - 2) * 66 * 64,
            66 * 64 * sizeof(ushort));
        DAT_TextureRenderCoreObject.bitmapFaceSizes[DAT_GameSynchronyState.currentPlayerSlotID + 19]
            = 66 * 64 * sizeof(ushort);
    }

}
}
