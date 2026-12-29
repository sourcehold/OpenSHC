#include "../LobbyMenu.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"

#ifdef UNICODE
#include "OpenSHC/Global.func.hpp"
#endif

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00429680
        // FUNCTION: STRONGHOLDCRUSADER 0x00429650
        void LobbyMenu::CallbackSetMultiplayerSpeedLevel()
        {
            DAT_GameSynchronyState.queueCommand(Synchrony::GCT_CHANGE_GAME_INTENSITY_OR_BALANCE);
            DAT_GameSynchronyState.field_0x1072e8 = -1;
            DAT_GameSynchronyState.field_0x1072ec = -1;
            // "Game Speed"
#ifdef UNICODE
            OpenSHC::Global::PrintToDestination(DAT_GameSynchronyState.receivedChatMessage, TEXT(S__S__D_005A2284),
                DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 82),
                DAT_GameSynchronyState.skirmishGameSpeedLevel);
#else
            OS::_sprintf(DAT_GameSynchronyState.receivedChatMessage, s__s__d_005a2284,
                DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_XPLAY_WAITING_ROOM, 82),
                DAT_GameSynchronyState.skirmishGameSpeedLevel);
#endif
            DAT_UserTextHandlerState.copyIntoTextArray(DAT_GameSynchronyState.receivedChatMessage);
            // Tell everyone but the player who changed it.
            for (int receiver = 0; receiver < 9; ++receiver) {
                DAT_GameSynchronyState.DAT_ChatMessageReceiverArray[receiver] = 1;
            }
            DAT_GameSynchronyState.DAT_ChatMessageReceiverArray[DAT_GameSynchronyState.currentPlayerSlotID] = 0;
            DAT_GameSynchronyState.DAT_ChatTauntOrMessage = 10000;
            DAT_GameSynchronyState.queueCommand(Synchrony::GCT_TAUNT_OR_CHAT);
            DAT_UserTextHandlerState.clearEntry(DAT_UserTextHandlerState.textArrayIndex);
        }

    }
}
}
