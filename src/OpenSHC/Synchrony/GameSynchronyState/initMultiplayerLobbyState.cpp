#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/Audio/MSS/SoundSystem.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Input/MouseState.func.hpp"
#include "OpenSHC/Synchrony.func.hpp"
#include "OpenSHC/UI/DisplayElements.func.hpp"
#include "OpenSHC/UI/MenuItems/LobbyMenu.func.hpp"
#include "OpenSHC/UI/MenuModalComposition.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/DisplayElementID.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_BlendingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition2.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition3.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_VideoBikQueue.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0048C340
    // FUNCTION: STRONGHOLDCRUSADER 0x0048C230
    void GameSynchronyState::initMultiplayerLobbyState()
    {
        this->packetsTransmitted = 0;
        this->DAT_GameHalted = 0;
        this->lateCommandPenalty = 0;
        this->field_0xbf0 = 0;
        this->DAT_HashCountdown = 0;
        this->quitGameVoteState = 0;
        this->isAnnouncementPending = 0;
        this->connectionNoticeShown = 0;
        this->farAheadGameSpeed = 1;
        this->clearChatEvents();
        DAT_GameCore.gameMode_2 = Game::GM_SKIRMISH_AND_MULTIPLAYER;
        DAT_GameState.resetTeams();
        this->latencyHistoryIndex = -1;
        this->latencyHistoryLength = 5;
        this->laggingPlayerID = 0;
        this->lagNotificationTime = 0;
        this->gameVersionsMatch = FALSE;
        // isHost through the global instance: the original reads its absolute address.
        if (DAT_GameSynchronyState.isHost) {
            this->DAT_TwoIfNotHost = 2;
        }
        for (int player = 0; player < countof(this->isLeavingGame); ++player) {
            this->isLeavingGame[player] = 0;
            this->matchTimes[player] = -1;
            this->field_0x109e80[player] = 0;
            this->field_0x75c[player] = 0;
            this->allianceRequestTime[player] = 0;
            this->isSlotClaimed[player] = 0;
            this->currentAIArray[player] = 0;
            this->aiVariationArray[player] = 0;
            this->DAT_ReceivedAIVFileAvailabilityPerAIArray[player][0] = -1;
            this->HASH_HashTotal[player] = 0;
            this->DAT_PlayerMatchTimes[player] = 0;
            this->isPlayerReady[player] = 0;
            this->isSnapshotSlotClaimed[player] = 0;
            this->DAT_PlayerGroupArray[player] = 0;
            this->isIncludedPlayer[player] = FALSE;
            this->DAT_MultiplayerGameVersions[player] = 0;
            this->slotActionPending[player] = 0;
            // Six stores rather than a loop over the domains, which moves the loop's base pointer and loses the match.
            this->HASH_PartialHashPerPlayer.player[player].domain[0] = 0;
            this->HASH_PartialHashPerPlayer.player[player].domain[1] = 0;
            this->HASH_PartialHashPerPlayer.player[player].domain[2] = 0;
            this->HASH_PartialHashPerPlayer.player[player].domain[3] = 0;
            this->HASH_PartialHashPerPlayer.player[player].domain[4] = 0;
            this->HASH_PartialHashPerPlayer.player[player].domain[5] = 0;
            for (int entry = 0; entry < countof(this->historicalLagInfoPerPlayer[0]); ++entry) {
                this->historicalLagInfoPerPlayer[player][entry][0] = 0;
            }
            this->connectionLagInfoArray[player].average1 = 0;
            this->connectionLagInfoArray[player].checkFor0 = 0;
            this->connectionLagInfoArray[player].time = 0;
            this->DAT_ChatMessageReceiverArray[player] = 1;
            this->finalResults.finalTimeAlive[player] = 0;
            this->finalResults.finalBuildingsBurned[player] = 0;
            this->finalResults.finalBuidingsDestroyed[player] = 0;
            this->finalResults.finalFoodProduced[player] = 0;
            this->finalResults.finalWeaponsProduced[player] = 0;
            this->finalResults.finalIronProduced[player] = 0;
            this->finalResults.finalStoneProduced[player] = 0;
            this->finalResults.finalWoodProduced[player] = 0;
            this->finalResults.finalPitchProduced[player] = 0;
            this->finalResults.finalKilledLords[player] = 0;
            this->finalResults.finalTroopsKilledWeighted[player] = 0;
            this->finalResults.finalBuildingsDestroyedWeighted[player] = 0;
            this->finalResults.finalTroopsProduced[player] = 0;
            this->finalResults.finalGoodsRecieved[player] = 0;
            this->finalResults.finalGoodsSent[player] = 0;
            this->finalResults.unknownShortArray1[player] = 0;
            this->finalResults.unknownShortArray2[player] = 0;
            this->finalResults.finalDateOfDeathInMonths[player] = 0;
            this->finalResults.tail.tail2.field_0x0[player] = 0;
            this->finalResults.tail.tail2.field_0x24[player] = 0;
            this->finalResults.tail.tail2.field_0x48[player] = 0;
            this->mapSendingFileHandles[player] = NULL;
        }
        for (int i = 0; i < countof(this->skirmishUnknownSetting1); ++i) {
            this->skirmishUnknownSetting1[i] = 1;
        }
        this->skirmishStartGold = 0;
        this->skirmishDefaultPopularity = 100;
        this->skirmishGameSpeedLevel = 40;
        this->field_0x1072e8 = -1;
        this->field_0x1072ec = -1;
        this->skirmishCurrentAdvantageBalance = 3;
        this->skirmishTechLevel = 4;
        this->skirmishGameIntensityType = 1;
        this->skirmishGameIntensityType2 = 1;
        this->skirmishWinCondition = 0;
        this->skirmishTroopsCostGold = 1;
        this->lobbyMapSortOrder = 6;
        // Only autosave intervals of 5, 10 and 20 minutes (or none) are kept.
        if (this->skirmishAutoSaveEveryMinutes != 0 && this->skirmishAutoSaveEveryMinutes != 5
            && this->skirmishAutoSaveEveryMinutes != 10 && this->skirmishAutoSaveEveryMinutes != 20) {
            this->skirmishAutoSaveEveryMinutes = 10;
        }
        this->isSaveInProgress = 0;
        this->lastAutoSaveTime = 0;
        this->commandDelay = 35;
        DAT_GameState.mapAndTime.gameOver = FALSE;
        this->resetGameCommands();
        DAT_GameCore.mapTimeInTicks = 0;
        this->syncStatus = 0;
        this->isDesyncDetected = 0;
        this->skirmishStrongWalls = 0;
        this->skirmishAlliances = 0;
        this->skirmishNoCowThrowing = 0;
        this->skirmishNoDogs = 0;
        this->skirmishNoRushSetting = 0;
        this->skirmishExtremeMode = 1;
        this->skirmishExtremeMode2 = 0;
        this->DAT_MapFileReceivingState = 0;
        DAT_GameState.mapAndTime.skirmishFogOfWar = 0;
        UI::DisplayElements::CheckDisplayElementByIDAndSetForUnlimitedDisplay(UI::Enums::DEID_WIN_DEFEAT_WINDOW, 0);
        DAT_MouseState.resetMouseButtonStates();
        DAT_VideoBikQueue.storedMessages_0x924 = 0;
        DAT_MenuModalComposition1.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
        DAT_MenuModalComposition2.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
        DAT_MenuModalComposition3.activateModalDialog(UI::Enums::MMT_NONE, FALSE);
        DAT_SoundSystemState.stopAllActiveSounds();
        DAT_GameCore.isInGame = FALSE;
        // The players' colours go back to the defaults.
        for (int slot = 0; slot < countof(DAT_BlendingDefinedData.PlayerSlotUnitColor); ++slot) {
            DAT_BlendingDefinedData.PlayerSlotUnitColor[slot]
                = DAT_BlendingDefinedData.DefaultPlayerSlotUnitColor[slot];
        }
        // The field and the slot request through the global instance: the original uses its absolute address.
        DAT_GameSynchronyState.field_0x106ee4 = 1;
        OpenSHC::UI::MenuItems::LobbyMenu::InitSkirmishLobbyData();
        this->setDirectPlaySessionDescription();
        DAT_GameSynchronyState.queueCommand(Synchrony::GCT_ASK_FOR_SLOT_ASSIGNMENT);
        DAT_GameCore.menuTabToSwitchTo.tabType = UI::Enums::BASMTT_NONE;
        DAT_GameCore.switchToMenuView(UI::Enums::MVT_LOBBY_MENU, 0);
    }

}
}
