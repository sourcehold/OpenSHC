#include "../Synchrony.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Synchrony.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/Commands/GameCommandType.hpp"
#include "OpenSHC/Game/CampaignTrailMission.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/TrailType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/CHAR_ARRAY_00eb0ab0.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"

namespace OpenSHC {

using Commands::GameCommandType;
using Game::CampaignTrailMission;
using Game::GameMode;
using Game::TrailType;
using WindowsHelper::Enums::BOOLEnum;

// FUNCTION: STRONGHOLDCRUSADER 0x004C6B20
void Synchrony::LoadSkirmishCampaignData(int missionID)
{
    char character;
    char* source;
    int* slot;
    int index;
    int team;
    int highestTeam;
    char (*nameChar)[250];
    CampaignTrailMission* mission;
    mission = DAT_SkirmishDefinedData::instance.SkirmishTrailMissions + missionID;
    if (DAT_GameCore::instance.currentTrailType == Game::TT_EXTREME) {
        mission = DAT_SkirmishDefinedData::instance.ExtremeTrailMissions + missionID;
    } else if (DAT_GameCore::instance.currentTrailType == Game::TT_WARCHEST) {
        mission = DAT_SkirmishDefinedData::instance.WarchestTrailMissions + missionID;
    }
    // strcpy of the map name
    source = (char*)(mission->mapNameAddress);
    highestTeam = (int)CHAR_ARRAY_00eb0ab0::instance - (int)source;
    do {
        character = *source;
        source[highestTeam] = character;
        source++;
    } while (character != '\0');
    MACRO_CALL(OS_Func::_memset)(
        DAT_GameSynchronyState::instance.DAT_PlayerNames, 0, sizeof(DAT_GameSynchronyState::instance.DAT_PlayerNames));
    // clears currentPlayerFullIDArray, currentAIArray and aiVariationArray, which lie 0x6c bytes apart
    slot = DAT_GameSynchronyState::instance.currentAIArray;
    do {
        slot[-27] = -1;
        *slot = 0;
        slot[9] = -1;
        slot++;
    } while ((int)slot < (int)(DAT_GameSynchronyState::instance.currentAIArray
                 + countof(DAT_GameSynchronyState::instance.currentAIArray)));
    // strcpy of the player's name
    source = MACRO_CALL_MEMBER(Text::UserTextHandler_Func::getTextArrayPointer, DAT_UserTextHandlerState::ptr)(0);
    nameChar = DAT_GameSynchronyState::instance.DAT_PlayerNames + 1;
    do {
        character = *source;
        (*nameChar)[0] = character;
        source++;
        nameChar = (char (*)[250])(*nameChar + 1);
    } while (character != '\0');
    DAT_GameSynchronyState::instance.isHost = TRUE;
    DAT_GameSynchronyState::instance.currentGameMode = Game::GM_SKIRMISH_SINGLE_PLAYER;
    MACRO_CALL_MEMBER(Synchrony::GameSynchronyState_Func::queueCommand, DAT_GameSynchronyState::ptr)(
        Commands::GCT_ASK_FOR_SLOT_ASSIGNMENT);
    for (int i = 1; i < mission->numberOfPlayers; i++) {
        DAT_GameSynchronyState::instance.currentAIArray[i + 1] = mission->playerAI[i];
        MACRO_CALL(Synchrony_Func::ResetAiVariationArrayValue)(i + 1);
    }
    MACRO_CALL(Synchrony_Func::SetAIPlayerNickNames)();
    highestTeam = mission->numberOfPlayers;
    index = 0;
    slot = mission->teams;
    do {
        DAT_GameSynchronyState::instance.DAT_PlayerGroupArray[index + 1] = (byte)*slot;
        if (index >= highestTeam) {
            DAT_GameSynchronyState::instance.DAT_PlayerGroupArray[index + 1] = 0xff; // no player in this slot
        }
        index++;
        slot++;
    } while (index < countof(mission->teams));
    highestTeam = 0;
    index = 1;
    do {
        byte const group = DAT_GameSynchronyState::instance.DAT_PlayerGroupArray[index];
        team = (int)(char)group;
        DAT_GameState::instance.mapAndTime.playerGroupArray[index] = team;
        if ((char)group > 0) {
            DAT_GameState::instance.mapAndTime.playerTeams[index] = team;
            if (team > highestTeam) {
                highestTeam = team;
            }
        }
        index++;
    } while (index < countof(DAT_GameSynchronyState::instance.DAT_PlayerGroupArray));
    // players without a team each get a team of their own
    index = 1;
    do {
        if (DAT_GameSynchronyState::instance.DAT_PlayerGroupArray[index] == 0) {
            highestTeam++;
            DAT_GameState::instance.mapAndTime.playerTeams[index] = highestTeam;
        }
        index++;
    } while (index < countof(DAT_GameSynchronyState::instance.DAT_PlayerGroupArray));
    DAT_GameSynchronyState::instance.skirmishCurrentAdvantageBalance = mission->fairness;
    DAT_GameSynchronyState::instance.skirmishGameIntensityType = mission->startLevels;
    memset(DAT_GameSynchronyState::instance.playerPositionsArray, -10,
        sizeof(DAT_GameSynchronyState::instance.playerPositionsArray));
    slot = mission->positions;
    highestTeam = 0;
    do {
        if (*slot != 0) {
            DAT_GameSynchronyState::instance.playerPositionsArray[*slot - 1] = (char)highestTeam;
        }
        highestTeam++;
        slot++;
    } while (highestTeam < countof(mission->positions));
}

}
