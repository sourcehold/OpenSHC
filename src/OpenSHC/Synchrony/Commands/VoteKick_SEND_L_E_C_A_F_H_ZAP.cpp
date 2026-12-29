// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../Commands.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0048B5F0
    // FUNCTION: STRONGHOLDCRUSADER 0x0048B4E0
    void Commands::VoteKick_SEND_L_E_C_A_F_H_ZAP()
    {
        DAT_GameSynchronyState.DAT_CommandSize = 4;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0,
                2, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam1,
                2, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        short readBuffer;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&readBuffer, 2,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.DAT_GameCommandParam0 = readBuffer;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&readBuffer, 2,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.DAT_GameCommandParam1 = readBuffer;
        if ((DAT_GameSynchronyState.DAT_GameCommandParam0 == DAT_GameSynchronyState.currentPlayerSlotID)
            && (DAT_GameSynchronyState.connectionNoticeShown == 0)) {
            DAT_GameSynchronyState.connectionNoticeShown = 0;
            _tcscpy(DAT_GameSynchronyState.receivedChatMessage,
                DAT_TextManagerObject.getTextStringInGroupAtOffset(
                    OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, DAT_GameSynchronyState.DAT_GameCommandParam1));
            DAT_GameSynchronyState.addChatMessageToDisplayList(DAT_GameSynchronyState.currentPlayerSlotID, 0);
        }
        if (DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_GameSynchronyState.DAT_GameCommandParam0] != -1) {
            if (DAT_GameSynchronyState.DPLAYX_4A != NULL) {
                DAT_GameSynchronyState.DPLAYX_4A->DestroyPlayer(
                    DAT_GameSynchronyState.currentPlayerFullIDArray[DAT_GameSynchronyState.DAT_GameCommandParam0]);
            }
            DAT_GameState.destroyPlayerCompletely(DAT_GameSynchronyState.DAT_GameCommandParam0);
            int const playerID = DAT_GameSynchronyState.DAT_GameCommandParam0;
            int const lordID = DAT_GameState.playerDataArray[DAT_GameSynchronyState.DAT_GameCommandParam0].lordID;
            if (DAT_UnitsState.units[lordID].uid
                == DAT_GameState.playerDataArray[DAT_GameSynchronyState.DAT_GameCommandParam0].lordUID) {
                DAT_UnitsState.units[lordID].lastEncounteredEnemyPlayerID = 0;
            }
            DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] = -1;
            DAT_GameSynchronyState.isPlayerReady[DAT_GameSynchronyState.DAT_GameCommandParam0] = 0;
            // "has left the game"
            _tcscpy(DAT_GameSynchronyState.receivedChatMessage,
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 89));
            DAT_GameSynchronyState.addChatMessageToDisplayList(DAT_GameSynchronyState.DAT_GameCommandParam0, 0);
            TCHAR_CLEAR(DAT_GameSynchronyState.DAT_PlayerNames[DAT_GameSynchronyState.DAT_GameCommandParam0]);
            DAT_GameSynchronyState.resyncStagePerPlayer[DAT_GameSynchronyState.DAT_GameCommandParam0] = 2;
            DAT_GameSynchronyState.syncRelatedStatusArray[DAT_GameSynchronyState.DAT_GameCommandParam0] = 1;
        }
    }

}
}
