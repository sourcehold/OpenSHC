#include "../Global.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/UI/GreatestLord.func.hpp"
#include "OpenSHC/AI/AITypeA.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/UI/Enums/JokeAIMessageIndex.hpp"

#include "OpenSHC/Globals/BOOLEnum_02427470.hpp"
#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DWORD_0242746c.hpp"
#include "OpenSHC/Globals/FLAG_JokeAIMessageArray.hpp"
#include "OpenSHC/Globals/TIME_ReceivedMessage_1.hpp"
#include "OpenSHC/Globals/TIME_Sum_1.hpp"

namespace OpenSHC {

// FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0057BDE0
// FUNCTION: STRONGHOLDCRUSADER 0x0057B9C0
void Global::PlayJokeVideoBasedOnCurrentTimeAndPlayTime()
{
    // A function-local static (the last check's time) with its initialisation guard bit.
    if (!(BOOLEnum_02427470 & TRUE)) {
        BOOLEnum_02427470 |= TRUE;
        DWORD_0242746c = timeGetTime();
    }
    if (!DAT_GameCore.getAreWeInAInGameMenu() || DAT_GameSynchronyState.currentGameMode == Game::GM_SOLITARY
        || TIME_ReceivedMessage_1 != 0) {
        return;
    }
    DWORD const now = timeGetTime();
    if (now - DWORD_0242746c < 10 * 1000) {
        return;
    }
    DWORD_0242746c = now;
    __time64_t currentTime;
    OS::__time64(&currentTime);
    tm* const localTime = OS::_localtime(&currentTime);
    if (!FLAG_JokeAIMessageArray[OpenSHC::UI::Enums::JAMI_CHRISTMAS_RAT_SNAKE_PIG_WOLF] && localTime->tm_mon == 11
        && localTime->tm_mday == 25) {
        // Christmas day
        for (int aiType = AI::AITA_WOLF; aiType > AI::AITA_NULL; --aiType) {
            if (DAT_AICState.aiOfTypeInCurrentGame(aiType)) {
                DAT_AICState.playJokeBikFromAIToHuman(DAT_GameSynchronyState.currentPlayerSlotID, aiType);
                FLAG_JokeAIMessageArray[OpenSHC::UI::Enums::JAMI_CHRISTMAS_RAT_SNAKE_PIG_WOLF] = TRUE;
                break;
            }
        }
    }
    // The rest depends on how long the game has been running.
    if (!FLAG_JokeAIMessageArray[OpenSHC::UI::Enums::JAMI_ABBOT] && DAT_AICState.aiOfTypeInCurrentGame(AI::AITA_ABBOT)
        && now - TIME_Sum_1 > 24 * 60 * 60 * 1000) {
        DAT_AICState.playJokeBikFromAIToHuman(DAT_GameSynchronyState.currentPlayerSlotID, AI::AITA_ABBOT);
        FLAG_JokeAIMessageArray[OpenSHC::UI::Enums::JAMI_ABBOT] = TRUE;
    }
    if (!FLAG_JokeAIMessageArray[OpenSHC::UI::Enums::JAMI_CALIPH] && DAT_AICState.aiOfTypeInCurrentGame(AI::AITA_CALIPH)
        && now - TIME_Sum_1 > 3 * 60 * 60 * 1000 && UI::GreatestLord::IfAiGreatestLordGetAiType() == AI::AITA_CALIPH) {
        DAT_AICState.playJokeBikFromAIToHuman(DAT_GameSynchronyState.currentPlayerSlotID, AI::AITA_CALIPH);
        FLAG_JokeAIMessageArray[OpenSHC::UI::Enums::JAMI_CALIPH] = TRUE;
    }
    if (!FLAG_JokeAIMessageArray[OpenSHC::UI::Enums::JAMI_EMIR] && DAT_AICState.aiOfTypeInCurrentGame(AI::AITA_EMIR)
        && now - TIME_Sum_1 > 5 * 60 * 60 * 1000) {
        DAT_AICState.playJokeBikFromAIToHuman(DAT_GameSynchronyState.currentPlayerSlotID, AI::AITA_EMIR);
        FLAG_JokeAIMessageArray[OpenSHC::UI::Enums::JAMI_EMIR] = TRUE;
    }
    if (!FLAG_JokeAIMessageArray[OpenSHC::UI::Enums::JAMI_FREDERICK]
        && DAT_AICState.aiOfTypeInCurrentGame(AI::AITA_FREDERICK) && now - TIME_Sum_1 > 2 * 60 * 60 * 1000
        && localTime->tm_hour == 2 && localTime->tm_min == 0) {
        DAT_AICState.playJokeBikFromAIToHuman(DAT_GameSynchronyState.currentPlayerSlotID, AI::AITA_FREDERICK);
        FLAG_JokeAIMessageArray[OpenSHC::UI::Enums::JAMI_FREDERICK] = TRUE;
    }
    if (!FLAG_JokeAIMessageArray[OpenSHC::UI::Enums::JAMI_MARSHAL]
        && DAT_AICState.aiOfTypeInCurrentGame(AI::AITA_MARSHAL) && now - TIME_Sum_1 > 4 * 60 * 60 * 1000) {
        DAT_AICState.playJokeBikFromAIToHuman(DAT_GameSynchronyState.currentPlayerSlotID, AI::AITA_MARSHAL);
        FLAG_JokeAIMessageArray[OpenSHC::UI::Enums::JAMI_MARSHAL] = TRUE;
    }
    if (!FLAG_JokeAIMessageArray[OpenSHC::UI::Enums::JAMI_NIZAR] && DAT_AICState.aiOfTypeInCurrentGame(AI::AITA_NIZAR)
        && now - TIME_Sum_1 > 2 * 60 * 60 * 1000 && localTime->tm_hour == 3 && localTime->tm_min == 0) {
        DAT_AICState.playJokeBikFromAIToHuman(DAT_GameSynchronyState.currentPlayerSlotID, AI::AITA_NIZAR);
        FLAG_JokeAIMessageArray[OpenSHC::UI::Enums::JAMI_NIZAR] = TRUE;
    }
    if (!FLAG_JokeAIMessageArray[OpenSHC::UI::Enums::JAMI_PHILIPP]
        && DAT_AICState.aiOfTypeInCurrentGame(AI::AITA_PHILIPP) && now - TIME_Sum_1 > 2 * 60 * 60 * 1000
        && localTime->tm_hour == 0 && localTime->tm_min == 0) {
        DAT_AICState.playJokeBikFromAIToHuman(DAT_GameSynchronyState.currentPlayerSlotID, AI::AITA_PHILIPP);
        FLAG_JokeAIMessageArray[OpenSHC::UI::Enums::JAMI_PHILIPP] = TRUE;
    }
    if (!FLAG_JokeAIMessageArray[OpenSHC::UI::Enums::JAMI_RICHARD]
        && DAT_AICState.aiOfTypeInCurrentGame(AI::AITA_RICHARD) && now - TIME_Sum_1 > 2 * 60 * 60 * 1000
        && localTime->tm_hour == 4 && localTime->tm_min == 0) {
        DAT_AICState.playJokeBikFromAIToHuman(DAT_GameSynchronyState.currentPlayerSlotID, AI::AITA_RICHARD);
        FLAG_JokeAIMessageArray[OpenSHC::UI::Enums::JAMI_RICHARD] = TRUE;
    }
    if (!FLAG_JokeAIMessageArray[OpenSHC::UI::Enums::JAMI_SALADIN]
        && DAT_AICState.aiOfTypeInCurrentGame(AI::AITA_SALADIN) && now - TIME_Sum_1 > 2 * 60 * 60 * 1000
        && localTime->tm_hour == 5 && localTime->tm_min == 0) {
        DAT_AICState.playJokeBikFromAIToHuman(DAT_GameSynchronyState.currentPlayerSlotID, AI::AITA_SALADIN);
        FLAG_JokeAIMessageArray[OpenSHC::UI::Enums::JAMI_SALADIN] = TRUE;
    }
    if (!FLAG_JokeAIMessageArray[OpenSHC::UI::Enums::JAMI_SHERIFF]
        && DAT_AICState.aiOfTypeInCurrentGame(AI::AITA_SHERIFF) && now - TIME_Sum_1 > 200 * 60 * 1000
        && UI::GreatestLord::IfAiGreatestLordGetAiType() == AI::AITA_SHERIFF) {
        DAT_AICState.playJokeBikFromAIToHuman(DAT_GameSynchronyState.currentPlayerSlotID, AI::AITA_SHERIFF);
        FLAG_JokeAIMessageArray[OpenSHC::UI::Enums::JAMI_SHERIFF] = TRUE;
    }
    if (!FLAG_JokeAIMessageArray[OpenSHC::UI::Enums::JAMI_SULTAN] && DAT_AICState.aiOfTypeInCurrentGame(AI::AITA_SULTAN)
        && now - TIME_Sum_1 > 2 * 60 * 60 * 1000 && localTime->tm_hour == 1 && localTime->tm_min == 0) {
        DAT_AICState.playJokeBikFromAIToHuman(DAT_GameSynchronyState.currentPlayerSlotID, AI::AITA_SULTAN);
        FLAG_JokeAIMessageArray[OpenSHC::UI::Enums::JAMI_SULTAN] = TRUE;
    }
    if (!FLAG_JokeAIMessageArray[OpenSHC::UI::Enums::JAMI_WAZIR] && DAT_AICState.aiOfTypeInCurrentGame(AI::AITA_WAZIR)
        && now - TIME_Sum_1 > 210 * 60 * 1000 && UI::GreatestLord::IfAiGreatestLordGetAiType() == AI::AITA_WAZIR) {
        DAT_AICState.playJokeBikFromAIToHuman(DAT_GameSynchronyState.currentPlayerSlotID, AI::AITA_WAZIR);
        FLAG_JokeAIMessageArray[OpenSHC::UI::Enums::JAMI_WAZIR] = TRUE;
    }
}

}
