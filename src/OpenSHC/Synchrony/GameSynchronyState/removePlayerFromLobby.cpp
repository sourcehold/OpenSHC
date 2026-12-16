#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/AI/AIVState.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/UI/MenuItems/LobbyMenu.func.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_AIVState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Synchrony {

    using Synchrony::GameCommandType;
    using WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADER 0x00490380
    void GameSynchronyState::removePlayerFromLobby(int playerID)
    {
        this->syncRelatedStatusArray[playerID] = 1;
        BOOLEnum _inGameMenu = DAT_GameCore.getAreWeInAInGameMenu();
        if ((_inGameMenu) && (playerID != DAT_GameSynchronyState.currentPlayerSlotID)) {
            DAT_GameSynchronyState.DAT_GameCommandParam0 = playerID;
            DAT_GameSynchronyState.DAT_GameCommandParam1 = this->kickDueToLagStatusUnk;
            if ((!this->syncStatus) && (!this->saveRelated)) {
                DAT_GameSynchronyState.queueCommand((Synchrony::GameCommandType)(Synchrony::GCT_SEND_RESYNC_TILEMAPDATA2
                    | Synchrony::GCT_HOST_ANNOUNCE_TEAMS_AND_POSITIONS));
            } else {
                DAT_GameSynchronyState.queueCommand(Synchrony::GCT_LEAVE_GAME);
            }
            this->unknownIncrementBy40_01 += 40;
            this->unknownPlayerInfo_03[playerID] = 1;
            return;
        }
        this->DAT_PlayerNames[playerID][0] = '\0';
        this->currentPlayerFullIDArray[playerID] = -1;
        this->DAT_PlayerSlotArraySomeValue[playerID] = 0;
        DAT_GameSynchronyState.reparseMaps = TRUE;
        DAT_AIVState.hostChecksLobbyAIVAvailability();
        this->isIncludedPlayer[playerID] = FALSE;
        this->DAT_ReceivedAIVFileAvailabilityPerAIArray[playerID][0] = -1;
        OpenSHC::UI::MenuItems::LobbyMenu::RemovePositionOfPlayer(playerID);
        this->DAT_MultiplayerGameVersions[playerID] = 0;
        this->slotActionPending[playerID] = 0;
        if ((playerID != DAT_GameSynchronyState.currentPlayerSlotID) && (this->isHost)) {
            this->reorderTeamsAndPositions();
        }
    }

}
}
