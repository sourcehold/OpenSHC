// disable deprecation warnings for strcpy
#pragma warning(disable : 4996)

#include "../Skirmish.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/MenuItems/LobbyMenu.func.hpp"
#include "OpenSHC/Game/CampaignTrailMission.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/TrailType.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/CHAR_ARRAY_00eb0ab0.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"

#ifdef UNICODE
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"

#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"
#endif

namespace OpenSHC {
namespace Game {

    using Game::CampaignTrailMission;

    // FUNCTION: STRONGHOLDCRUSADER 0x004C6B20
    void Skirmish::LoadSkirmishCampaignData(int missionID)
    {
        CampaignTrailMission* mission = &DAT_SkirmishDefinedData.SkirmishTrailMissions[missionID];
        if (DAT_GameCore.currentTrailType == Game::TT_EXTREME) {
            mission = &DAT_SkirmishDefinedData.ExtremeTrailMissions[missionID];
        } else if (DAT_GameCore.currentTrailType == Game::TT_WARCHEST) {
            mission = &DAT_SkirmishDefinedData.WarchestTrailMissions[missionID];
        }
#ifdef UNICODE
        DAT_WideCharMultiByteState.multiByteToWideCharacter(CHAR_ARRAY_00eb0ab0, mission->mapNameAddress);
#else
        strcpy(CHAR_ARRAY_00eb0ab0, mission->mapNameAddress);
#endif
#ifdef UNICODE
        // fixme: memset takes bytes, but the language versions pass the count of characters, so only the first
        // half of each name is cleared
        for (int i = 0; i < countof(DAT_GameSynchronyState.DAT_PlayerNames); ++i) {
            OS::_memset(DAT_GameSynchronyState.DAT_PlayerNames[i], 0,
                TCHAR_COUNT(sizeof(DAT_GameSynchronyState.DAT_PlayerNames[i])));
        }
#else
        OS::_memset(DAT_GameSynchronyState.DAT_PlayerNames, 0, sizeof(DAT_GameSynchronyState.DAT_PlayerNames));
#endif
        // a do loop: as a for, MSVC unrolls the constant trip count (99.2% -> 66.4%)
        int player = 0;
        do {
            DAT_GameSynchronyState.currentPlayerFullIDArray[player] = -1;
            DAT_GameSynchronyState.currentAIArray[player] = 0;
            DAT_GameSynchronyState.aiVariationArray[player] = -1;
            player++;
        } while (player < countof(DAT_GameSynchronyState.currentAIArray));
        _tcscpy(DAT_GameSynchronyState.DAT_PlayerNames[1], DAT_UserTextHandlerState.getTextArrayPointer(0));
        DAT_GameSynchronyState.isHost = TRUE;
        DAT_GameSynchronyState.currentGameMode = Game::GM_SKIRMISH_SINGLE_PLAYER;
        DAT_GameSynchronyState.queueCommand(Synchrony::GCT_ASK_FOR_SLOT_ASSIGNMENT);
        // the mission lists the AI of every player after the first, which is the human
        for (int i = 1; i < mission->numberOfPlayers; i++) {
            DAT_GameSynchronyState.currentAIArray[i + 1] = mission->playerAI[i];
            OpenSHC::UI::MenuItems::LobbyMenu::ResetAiVariationArrayValue(i + 1);
        }
        OpenSHC::UI::MenuItems::LobbyMenu::SetAIPlayerNickNames();
        for (int i = 0; i < countof(DAT_GameSynchronyState.DAT_PlayerGroupArray) - 1; i++) {
            DAT_GameSynchronyState.DAT_PlayerGroupArray[i + 1] = mission->teams[i];
            if (i >= mission->numberOfPlayers) {
                DAT_GameSynchronyState.DAT_PlayerGroupArray[i + 1] = -1;
            }
        }
        // players in a group play as that team; the others each get a team of their own after the highest group
        int highestTeam = 0;
        // both team loops stay do-while: as for loops MSVC unrolls them (quick_diff 0.99 -> 0.71; 0.89 / 0.86 each)
        int playerID = 1;
        do {
            char const group = DAT_GameSynchronyState.DAT_PlayerGroupArray[playerID];
            DAT_GameState.mapAndTime.playerGroupArray[playerID] = group;
            if (group > 0) {
                DAT_GameState.mapAndTime.playerTeams[playerID] = group;
                if (group > highestTeam) {
                    highestTeam = group;
                }
            }
            playerID++;
        } while (playerID < countof(DAT_GameSynchronyState.DAT_PlayerGroupArray));
        // a do loop: as a for, MSVC unrolls the constant trip count (99.2% -> 66.4%)
        playerID = 1;
        do {
            if (DAT_GameSynchronyState.DAT_PlayerGroupArray[playerID] == 0) {
                highestTeam++;
                DAT_GameState.mapAndTime.playerTeams[playerID] = highestTeam;
            }
            playerID++;
        } while (playerID < countof(DAT_GameSynchronyState.DAT_PlayerGroupArray));
        DAT_GameSynchronyState.skirmishCurrentAdvantageBalance = mission->fairness;
        DAT_GameSynchronyState.skirmishGameIntensityType = mission->startLevels;
        memset(DAT_GameSynchronyState.playerPositionsArray, -10, sizeof(DAT_GameSynchronyState.playerPositionsArray));
        // position N of the map goes to the player that lists it
        for (int i = 0; i < countof(DAT_GameSynchronyState.playerPositionsArray); i++) {
            if (mission->positions[i] != 0) {
                DAT_GameSynchronyState.playerPositionsArray[mission->positions[i] - 1] = i;
            }
        }
    }

}
}
