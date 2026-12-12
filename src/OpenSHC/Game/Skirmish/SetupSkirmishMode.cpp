#include "../../Game.func.hpp"
#include "../Skirmish.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Synchrony.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/Actions.func.hpp"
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

    // FUNCTION: STRONGHOLDCRUSADER 0x004C68D0
    void Skirmish::SetupSkirmishMode(int skirmishTrailMission)
    {
        CampaignTrailMission* mission;
        if (DAT_GameCore::instance.currentTrailType == Game::TT_EXTREME) {
            mission = &DAT_SkirmishDefinedData::instance.ExtremeTrailMissions[skirmishTrailMission];
        } else if (DAT_GameCore::instance.currentTrailType == Game::TT_WARCHEST) {
            mission = &DAT_SkirmishDefinedData::instance.WarchestTrailMissions[skirmishTrailMission];
        } else {
            mission = &DAT_SkirmishDefinedData::instance.SkirmishTrailMissions[skirmishTrailMission];
        }
        MACRO_CALL_MEMBER(Synchrony::GameSynchronyState_Func::setupSkirmishLobby, DAT_GameSynchronyState::ptr)();
        DAT_GameSynchronyState::instance.isHost = TRUE;
        DAT_GameSynchronyState::instance.currentGameMode = Game::GM_SKIRMISH_SINGLE_PLAYER;
        DAT_GameSynchronyState::instance.DPLAYX_ReceivedPlayerID = 1;
        DAT_GameCore::instance.gameMode_2 = Game::GM_SKIRMISH_AND_MULTIPLAYER;
        memset(DAT_GameSynchronyState::instance.DAT_PlayerNames, 0,
            sizeof(DAT_GameSynchronyState::instance.DAT_PlayerNames));
        // one counter for all loops on purpose: a fresh `int i` per loop compiles 22 instructions longer
        int i;
        for (i = 0; i < countof(DAT_GameSynchronyState::instance.currentPlayerFullIDArray); i++) {
            DAT_GameSynchronyState::instance.currentPlayerFullIDArray[i] = -1;
            DAT_GameSynchronyState::instance.currentAIArray[i] = 0;
            DAT_GameSynchronyState::instance.aiVariationArray[i] = -1;
        }
        strcpy(DAT_GameSynchronyState::instance.DAT_PlayerNames[1],
            MACRO_CALL_MEMBER(Text::UserTextHandler_Func::getTextArrayPointer, DAT_UserTextHandlerState::ptr)(0));
        MACRO_CALL_MEMBER(Synchrony::GameSynchronyState_Func::queueCommand, DAT_GameSynchronyState::ptr)(
            Synchrony::GCT_ASK_FOR_SLOT_ASSIGNMENT);
        for (i = 0; i < countof(DAT_GameSynchronyState::instance.DAT_PlayerSlotArraySomeValue); i++) {
            DAT_GameSynchronyState::instance.DAT_PlayerSlotArraySomeValue[i] = 1;
        }
        DAT_GameSynchronyState::instance.skirmishRelated1 = -1;
        DAT_GameCore::instance.mapU4Int0 = 0;
        // the trail mission lists the AI of each player in turn; player 1 is the human
        for (i = 1; i < mission->numberOfPlayers; i++) {
            DAT_GameSynchronyState::instance.currentAIArray[i + 1] = mission->playerAI[i];
            MACRO_CALL(Synchrony_Func::ResetAiVariationArrayValue)(i + 1);
        }
        memset(DAT_GameSynchronyState::instance.playerPositionsArray, -10,
            sizeof(DAT_GameSynchronyState::instance.playerPositionsArray));
        // positions are 1-based, 0 leaves the position free
        for (i = 0; i < countof(mission->positions); i++) {
            if (mission->positions[i] != 0) {
                DAT_GameSynchronyState::instance.playerPositionsArray[mission->positions[i] - 1] = (char)i;
            }
        }
        int const players = mission->numberOfPlayers;
        for (i = 0; i < countof(mission->teams); i++) {
            DAT_GameSynchronyState::instance.DAT_PlayerGroupArray[i + 1] = (char)mission->teams[i];
            if (i >= players) {
                DAT_GameSynchronyState::instance.DAT_PlayerGroupArray[i + 1] = -1;
            }
        }
        strcpy(DAT_GameSynchronyState::instance.mapName, mission->mapNameAddress);
        DAT_GameSynchronyState::instance.skirmishCurrentAdvantageBalance = mission->fairness;
        DAT_GameSynchronyState::instance.skirmishGameIntensityType = mission->startLevels;
        DAT_GameCore::instance.isSkirmishTrail = TRUE;
        int startDateInMonths;
        int monthsPerYear = 12;
        if (DAT_GameCore::instance.currentTrailType == Game::TT_EXTREME) {
            DAT_GameCore::instance.extremeTrailProgress = skirmishTrailMission;
            MACRO_CALL(UI::Actions_Func::LaunchSkirmishGame)(&mission->aiv1);
            startDateInMonths
                = DAT_GameCore::instance.extremeTrailStartDatesInMonths[DAT_GameCore::instance.extremeTrailProgress];
            DAT_GameCore::instance.extremeTrailStartDateMonths = startDateInMonths;
        } else if (DAT_GameCore::instance.currentTrailType == Game::TT_WARCHEST) {
            DAT_GameCore::instance.warchestTrailProgress = skirmishTrailMission;
            MACRO_CALL(UI::Actions_Func::LaunchSkirmishGame)(&mission->aiv1);
            startDateInMonths
                = DAT_GameCore::instance.warchestTrailStartDatesInMonths[DAT_GameCore::instance.warchestTrailProgress];
            DAT_GameCore::instance.warchestTrailStartDateMonths = startDateInMonths;
        } else {
            DAT_GameCore::instance.skirmishTrailProgress = skirmishTrailMission;
            MACRO_CALL(UI::Actions_Func::LaunchSkirmishGame)(&mission->aiv1);
            startDateInMonths
                = DAT_GameCore::instance.skirmishTrailStartDateInMonths[DAT_GameCore::instance.skirmishTrailProgress];
            DAT_GameCore::instance.skirmishTrailStartDateMonths = startDateInMonths;
        }
        DAT_GameState::instance.mapAndTime.year = startDateInMonths / monthsPerYear;
        DAT_GameState::instance.mapAndTime.month = startDateInMonths % monthsPerYear;
        DAT_GameSynchronyState::instance.finalResults.tail.tail1.yearStart = startDateInMonths / monthsPerYear;
        DAT_GameSynchronyState::instance.finalResults.tail.tail1.monthStart = startDateInMonths % monthsPerYear;
    }

}
}
