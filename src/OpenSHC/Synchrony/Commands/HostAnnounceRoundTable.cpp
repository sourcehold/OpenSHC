#include "../Commands.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00486150
    // FUNCTION: STRONGHOLDCRUSADER 0x00485F20
    void Commands::HostAnnounceRoundTable()
    {
        // the nine teams, the nine round table seats and whether the host's round table is open
        DAT_GameSynchronyState.DAT_CommandSize = 19;
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        char roundTableOpen = 0;
        if (DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_ROUNDTABLE) {
            roundTableOpen = 1;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(DAT_GameSynchronyState.DAT_PlayerGroupArray,
                sizeof(DAT_GameSynchronyState.DAT_PlayerGroupArray),
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                DAT_GameSynchronyState.DAT_RoundTableOrderArray,
                sizeof(DAT_GameSynchronyState.DAT_RoundTableOrderArray),
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&roundTableOpen, sizeof(roundTableOpen),
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(DAT_GameSynchronyState.DAT_PlayerGroupArray,
            sizeof(DAT_GameSynchronyState.DAT_PlayerGroupArray), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
            OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(DAT_GameSynchronyState.DAT_RoundTableOrderArray,
            sizeof(DAT_GameSynchronyState.DAT_RoundTableOrderArray),
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        char hostRoundTableOpen;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&hostRoundTableOpen, sizeof(hostRoundTableOpen),
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        // the tests below read the first flag (reading the received one loses the match)
        roundTableOpen = hostRoundTableOpen;
        if (!DAT_GameSynchronyState.isHost && DAT_GameCore.currentMenuViewType != OpenSHC::UI::Enums::MVT_LOBBY_MENU) {
            return;
        }
        // the round table opens and closes with the host's
        if (DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_NONE) {
            if (!roundTableOpen) {
                return;
            }
            DAT_MenuModalComposition1.activateModalDialog(OpenSHC::UI::Enums::MMT_ROUNDTABLE, FALSE);
        }
        if (!roundTableOpen && DAT_MenuModalComposition1.activeModalDialogID == OpenSHC::UI::Enums::MMT_ROUNDTABLE) {
            DAT_MenuModalComposition1.activeModalDialogID = OpenSHC::UI::Enums::MMT_NONE;
        }
    }

}
}
