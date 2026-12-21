// Best raw score kept for SHC_3BB0A8C1_0x004C68D0 SetupSkirmishMode: 83.2% (reccmp, build of 25b955a28e),
// source as of 25b955a28e (src/OpenSHC/Game/Skirmish/SetupSkirmishMode.cpp). Replaced in the commit that added this
// file by the skirmish mission assigned first (raw 73.1, kind 0.967 -> 0.997, delta 8 -> 1). Not built: see status/best-raw/README.md.

#include "../Skirmish.func.hpp"

#include "OpenSHC/Game.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Synchrony.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/Actions.func.hpp"
#include "OpenSHC/UI/MenuItems/LobbyMenu.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/TrailType.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"

namespace OpenSHC {
namespace Game {

    using Game::GameMode;
    using Game::GameMode2;
    using Game::TrailType;
    using Synchrony::GameCommandType;
    using WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADER 0x004C68D0
    void Skirmish::SetupSkirmishMode(int skirmishTrailMission)
    {
        CampaignTrailMission* mission;
        if (DAT_GameCore.currentTrailType == Game::TT_EXTREME) {
            mission = &DAT_SkirmishDefinedData.ExtremeTrailMissions[skirmishTrailMission];
        } else if (DAT_GameCore.currentTrailType == Game::TT_WARCHEST) {
            mission = &DAT_SkirmishDefinedData.WarchestTrailMissions[skirmishTrailMission];
        } else {
            mission = &DAT_SkirmishDefinedData.SkirmishTrailMissions[skirmishTrailMission];
        }
        DAT_GameSynchronyState.setupSkirmishLobby();
        DAT_GameSynchronyState.isHost = TRUE;
        DAT_GameSynchronyState.currentGameMode = Game::GM_SKIRMISH_SINGLE_PLAYER;
        DAT_GameSynchronyState.DPLAYX_ReceivedPlayerID = 1;
        DAT_GameCore.gameMode_2 = Game::GM_SKIRMISH_AND_MULTIPLAYER;
        memset(DAT_GameSynchronyState.DAT_PlayerNames, 0, sizeof(DAT_GameSynchronyState.DAT_PlayerNames));
        int i = 0;
        for (; i < 9; i++) {
            DAT_GameSynchronyState.currentPlayerFullIDArray[i] = -1;
            DAT_GameSynchronyState.currentAIArray[i] = 0;
            DAT_GameSynchronyState.aiVariationArray[i] = -1;
        }
        strcpy(DAT_GameSynchronyState.DAT_PlayerNames[1], DAT_UserTextHandlerState.getTextArrayPointer(0));
        DAT_GameSynchronyState.queueCommand(Synchrony::GCT_ASK_FOR_SLOT_ASSIGNMENT);
        for (i = 0; i < 9; i++) {
            DAT_GameSynchronyState.isPlayerReady[i] = 1;
        }
        DAT_GameSynchronyState.skirmishRelated1 = -1;
        DAT_GameCore.mapU4Int0 = 0;
        // the trail mission lists the AI of each player in turn; player 1 is the human
        for (i = 1; i < mission->numberOfPlayers; i++) {
            DAT_GameSynchronyState.currentAIArray[i + 1] = mission->playerAI[i];
            OpenSHC::UI::MenuItems::LobbyMenu::ResetAiVariationArrayValue(i + 1);
        }
        memset(DAT_GameSynchronyState.playerPositionsArray, -10, sizeof(DAT_GameSynchronyState.playerPositionsArray));
        for (i = 0; i < 8; i++) {
            if (mission->positions[i] != 0) {
                DAT_GameSynchronyState.playerPositionsArray[mission->positions[i] - 1] = (char)i;
            }
        }
        int const players = mission->numberOfPlayers;
        for (i = 0; i < 8; i++) {
            DAT_GameSynchronyState.DAT_PlayerGroupArray[i + 1] = (char)mission->teams[i];
            if (i >= players) {
                DAT_GameSynchronyState.DAT_PlayerGroupArray[i + 1] = -1;
            }
        }
        strcpy(DAT_GameSynchronyState.mapName, (char*)mission->mapNameAddress);
        DAT_GameSynchronyState.skirmishCurrentAdvantageBalance = mission->fairness;
        DAT_GameSynchronyState.skirmishGameIntensityType = mission->startLevels;
        DAT_GameCore.isSkirmishTrail = TRUE;
        int startDateInMonths;
        int monthsPerYear = 12;
        if (DAT_GameCore.currentTrailType == Game::TT_EXTREME) {
            DAT_GameCore.extremeTrailProgress = skirmishTrailMission;
            UI::Actions::LaunchSkirmishGame(&mission->aiv1);
            startDateInMonths = DAT_GameCore.extremeTrailStartDatesInMonths[DAT_GameCore.extremeTrailProgress];
            DAT_GameCore.extremeTrailStartDateMonths = startDateInMonths;
        } else if (DAT_GameCore.currentTrailType == Game::TT_WARCHEST) {
            DAT_GameCore.warchestTrailProgress = skirmishTrailMission;
            UI::Actions::LaunchSkirmishGame(&mission->aiv1);
            startDateInMonths = DAT_GameCore.warchestTrailStartDatesInMonths[DAT_GameCore.warchestTrailProgress];
            DAT_GameCore.warchestTrailStartDateMonths = startDateInMonths;
        } else {
            DAT_GameCore.skirmishTrailProgress = skirmishTrailMission;
            UI::Actions::LaunchSkirmishGame(&mission->aiv1);
            startDateInMonths = DAT_GameCore.skirmishTrailStartDateInMonths[DAT_GameCore.skirmishTrailProgress];
            DAT_GameCore.skirmishTrailStartDateMonths = startDateInMonths;
        }
        DAT_GameState.mapAndTime.year = startDateInMonths / monthsPerYear;
        DAT_GameState.mapAndTime.month = startDateInMonths % monthsPerYear;
        DAT_GameSynchronyState.finalResults.tail.tail1.yearStart = startDateInMonths / monthsPerYear;
        DAT_GameSynchronyState.finalResults.tail.tail1.monthStart = startDateInMonths % monthsPerYear;
    }

}
}
