#include "../Commands.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00489600
    // FUNCTION: STRONGHOLDCRUSADER 0x004894F0
    void Commands::TriggerLobbyPlayerInformationRefresh()
    {
        DAT_GameSynchronyState.DAT_CommandSize = 8;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0,
                4, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.isHost, 4,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE
            || DAT_GameSynchronyState.currentPlayerSlotID < 1 || DAT_GameSynchronyState.currentPlayerSlotID > 8) {
            return;
        }
        int parameter0;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&parameter0, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        int senderIsHost;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&senderIsHost, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        if (senderIsHost) {
            DAT_GameSynchronyState.DAT_HostPlayerSlotID = DAT_GameSynchronyState.protocolInvokerPlayerID;
        }
        DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_ANNOUNCE_GAME_VERSION);
        DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_ANNOUNCE_PLAYER_INFO);
        if (parameter0 == 1 && DAT_GameCore.lordIcon >= 2) {
            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_SHARE_AIV_HASH);
        }
    }

}
}
