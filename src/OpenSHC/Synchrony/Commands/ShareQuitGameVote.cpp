// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../Commands.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0048B440
    // FUNCTION: STRONGHOLDCRUSADER 0x0048B330
    void Commands::ShareQuitGameVote()
    {
        // the vote: 0 yes, 1 no, 2 the vote is called off
        DAT_GameSynchronyState.DAT_CommandSize = 4;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0,
                4, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        int const voter = DAT_GameSynchronyState.protocolInvokerPlayerID;
        if (DAT_GameSynchronyState.DAT_GameCommandParam0 == 2 || DAT_GameSynchronyState.DAT_GameCommandParam0 == 1) {
            // a no, or the vote called off, ends the vote
            DAT_GameSynchronyState.quitGameVoteState = 0;
            if (DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_ONLINE_VOTE_QUIT_GAME) {
                DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_NONE, FALSE);
            }
            if (DAT_GameSynchronyState.DAT_GameCommandParam0 == 1) {
                // "No"
                _tcscpy(DAT_GameSynchronyState.receivedChatMessage,
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, 23));
                DAT_GameSynchronyState.addChatMessageToDisplayList(voter, 0);
            }
        } else if (DAT_GameSynchronyState.quitGameVoteState == 2) {
            if (DAT_GameSynchronyState.DAT_GameCommandParam0 != 0) {
                return;
            }
            // a yes is noted, and once every slot has voted yes the game is ended for everyone
            DAT_GameSynchronyState.quitGameVoteArray[voter] = 1;
            BOOLEnum everyoneAgrees = TRUE;
            for (int slot = 1; slot < countof(DAT_GameSynchronyState.quitGameVoteArray); ++slot) {
                if (DAT_GameSynchronyState.quitGameVoteArray[slot] == 0) {
                    everyoneAgrees = FALSE;
                }
            }
            if (everyoneAgrees) {
                DAT_GameSynchronyState.DAT_GameCommandParam0 = 1;
                DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_KILL_GAME);
            }
        }
        if (DAT_GameSynchronyState.DAT_GameCommandParam0 == 0) {
            // "Yes"
            _tcscpy(DAT_GameSynchronyState.receivedChatMessage,
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_GAME_OPTIONS, 22));
            DAT_GameSynchronyState.addChatMessageToDisplayList(voter, 0);
        }
    }

}
}
