// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../Commands.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0048B390
    // FUNCTION: STRONGHOLDCRUSADER 0x0048B280
    void Commands::SendQuitGameQuestion()
    {
        DAT_GameSynchronyState.DAT_CommandSize = 0;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        if (DAT_GameSynchronyState.protocolInvokerPlayerID != DAT_GameSynchronyState.currentPlayerSlotID) {
            DAT_GameSynchronyState.quitGameVoteState = 1;
            DAT_GameSynchronyState.quitGameVoteRequestTime = timeGetTime();
            DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_ONLINE_VOTE_QUIT_GAME, FALSE);
        }
        // "End this game?"
        _tcscpy(DAT_GameSynchronyState.receivedChatMessage,
            DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 59));
        DAT_GameSynchronyState.addChatMessageToDisplayList(DAT_GameSynchronyState.protocolInvokerPlayerID, 0);
    }

}
}
