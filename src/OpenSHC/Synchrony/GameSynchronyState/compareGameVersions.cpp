// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"

namespace OpenSHC {
namespace Synchrony {

    using WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0048BE50
    // FUNCTION: STRONGHOLDCRUSADER 0x0048BD40
    void GameSynchronyState::compareGameVersions()
    {
        // the original reads some fields through the global instance rather than this, so they stay that way
        BOOLEnum const wasMatching = this->gameVersionsMatch;
        int firstVersion = -1;
        int lowestVersion = INT_MAX;
        this->gameVersionsMatch = TRUE;
        int player;
        for (player = 1; player < 9; ++player) {
            if (this->currentPlayerFullIDArray[player] != -1) {
                if (!this->isIncludedPlayer[player]) {
                    this->gameVersionsMatch = TRUE;
                    break;
                }
                if (firstVersion == -1) {
                    firstVersion = this->DAT_MultiplayerGameVersions[player];
                } else if (firstVersion != this->DAT_MultiplayerGameVersions[player]) {
                    this->gameVersionsMatch = FALSE;
                }
                if (lowestVersion > this->DAT_MultiplayerGameVersions[player]) {
                    lowestVersion = this->DAT_MultiplayerGameVersions[player];
                }
            }
        }
        if (!this->gameVersionsMatch) {
            if (wasMatching
                && (this->DAT_MultiplayerGameVersions[DAT_GameSynchronyState.currentPlayerSlotID] > lowestVersion)) {
                // "Someone has an old version, please get him or her to upgrade"
                _tcscpy(DAT_GameSynchronyState.receivedChatMessage,
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_MP_VERSION_CONTROL, 2));
                DAT_GameSynchronyState.addChatMessageToDisplayList(DAT_GameSynchronyState.DAT_GameCommandParam0, 0);
                int savedReceivers[9];
                for (int receiver = 0; receiver < 9; ++receiver) {
                    savedReceivers[receiver] = this->DAT_ChatMessageReceiverArray[receiver];
                    this->DAT_ChatMessageReceiverArray[receiver] = 0;
                    // fixme: player is always 9 here, so this reads currentPlayerFullIDArray[9], one past the end,
                    // which is DAT_CurrentPlayerFullIDArray2[0], not the receiver's slot
                    if (this->currentPlayerFullIDArray[player] != -1
                        && this->DAT_MultiplayerGameVersions[DAT_GameSynchronyState.currentPlayerSlotID]
                            > this->DAT_MultiplayerGameVersions[receiver]) {
                        this->DAT_ChatMessageReceiverArray[receiver] = 1;
                    }
                }
                this->DAT_ChatTauntOrMessage = 0;
                TCHAR currentText[100];
                _tcscpy(currentText, DAT_UserTextHandlerState.getCurrentText());
                // "You have an old version, please upgrade to the latest version"
                TCHAR* const oldVersionText
                    = DAT_TextManagerObject.getTextStringInGroupAtOffset(DE::SHCDE::TEXT_MP_VERSION_CONTROL, 1);
                DAT_UserTextHandlerState.setTextEntryAndUpdateCursor(4, oldVersionText);
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_TAUNT_OR_CHAT);
                DAT_UserTextHandlerState.setTextEntryAndUpdateCursor(4, currentText);
                for (int receiver = 0; receiver < 9; ++receiver) {
                    this->DAT_ChatMessageReceiverArray[receiver] = savedReceivers[receiver];
                }
            }
            if (DAT_GameSynchronyState.isPlayerReady[DAT_GameSynchronyState.currentPlayerSlotID] != 0) {
                DAT_GameSynchronyState.isPlayerReady[DAT_GameSynchronyState.currentPlayerSlotID] = 0;
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_HOST_ANNOUNCE_TEAMS_AND_POSITIONS);
            }
        }
    }

}
}
