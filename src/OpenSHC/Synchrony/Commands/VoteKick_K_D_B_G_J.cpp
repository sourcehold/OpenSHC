#include "../Commands.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/UI/MenuItems/OnlineVoteQuitAndQuitGame.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00485370
    // FUNCTION: STRONGHOLDCRUSADER 0x00485140
    void Commands::VoteKick_K_D_B_G_J()
    {
        DAT_GameSynchronyState.DAT_CommandSize = 4;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0,
                4, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            // every message still waiting to be sent is dropped
            if (DAT_GameSynchronyState.DPLAYX_4A != NULL) {
                DAT_GameSynchronyState.DPLAYX_4A->CancelMessage(0, 0);
            }
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        if (DAT_GameSynchronyState.DAT_GameCommandParam0 == 0) {
            DAT_MenuTextInputState.DAT_MenuOptionsActionParameter = 7;
            OpenSHC::UI::MenuItems::OnlineVoteQuitAndQuitGame::MenuItemActionHandler_General_ConfirmationDialogAnswer(
                22);
            return;
        }
        // nobody is left alive, and the mission ends
        memset(DAT_GameState.mapAndTime.playerIsAlive, 0, sizeof(DAT_GameState.mapAndTime.playerIsAlive));
        DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_MISSION_FINISHED_TRANSITION, 0);
    }

}
}
