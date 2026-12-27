#include "../AICState.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/AI/AIC/AICSpecification.hpp"
#include "OpenSHC/AI/AICState.hpp"
#include "OpenSHC/AI/AIStrengthType.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/Game/Player/PlayerData.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_AIVState.hpp"
#include "OpenSHC/Globals/DAT_BlendingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::AI::AICState;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D1570
    // FUNCTION: STRONGHOLDCRUSADER 0x004D1320
    void AICState::renderDebugDataAiInfo(int x, int y, int width, int height)
    {
        int playerID = 1;
        char text[1000];

        // One row of 24 pixels per player, starting one row below y
        y += 24;
        for (; playerID <= 8; playerID++, y += 24) {
            if (DAT_GameState.playerDataArray[playerID].gameEndState != 0) {
                continue;
            }
            if (DAT_GameState.playerDataArray[playerID].lordKilledByPlayerID != 0) {
                continue;
            }
            if (DAT_GameState.playerDataArray[playerID].aiType == OpenSHC::AI::AIT_NULL
                && DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] == -1) {
                continue;
            }

            int aiIndex = DAT_GameState.playerDataArray[playerID].aiType - 1;

            uint color = DAT_RenderingDefinedData.ColorArray[DAT_BlendingDefinedData.PlayerSlotUnitColor[playerID]];

            // Player number and name
            DAT_TextManagerObject.renderNumberToScreenWithBlend(
                playerID, x + 6, y, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
            // "-"
            DAT_TextManagerObject.renderTextToScreen(
                s___005a2280, x + 16, y, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_C2F0EB, 18, FALSE, 0);
            DAT_TextManagerObject.renderInGameTextWithShadow(DAT_GameSynchronyState.DAT_PlayerNames[playerID], x + 26,
                y + 1, OpenSHC::Text::TTA_LEFT, color, 0, 18, FALSE, 0);

            // Strength feeling
            if (DAT_GameState.playerDataArray[playerID].aiStrengthFeeling == OpenSHC::AI::AIST_WEAK) {
                // "Weak"
                DAT_TextManagerObject.renderInGameTextWithShadow(
                    s_Weak_005aad78, x + 202, y, OpenSHC::Text::TTA_LEFT, color, 0, 18, FALSE, 0);
            } else if (DAT_GameState.playerDataArray[playerID].aiStrengthFeeling == OpenSHC::AI::AIST_DEFAULT) {
                // "Normal"
                DAT_TextManagerObject.renderInGameTextWithShadow(
                    s_Normal_005aad70, x + 202, y, OpenSHC::Text::TTA_LEFT, color, 0, 18, FALSE, 0);
            } else {
                // "Strong"
                DAT_TextManagerObject.renderInGameTextWithShadow(
                    s_Strong_005aad68, x + 202, y, OpenSHC::Text::TTA_LEFT, color, 0, 18, FALSE, 0);
            }

            // Current AIV pause
            // "P:"
            DAT_TextManagerObject.renderInGameTextWithShadow(
                s_P__005aad64, x + 262, y, OpenSHC::Text::TTA_LEFT, color, 0, 18, FALSE, 0);
            DAT_TextManagerObject.renderNumberWithShadow(DAT_GameState.playerDataArray[playerID].aivCurrentPause,
                x + 264, y, OpenSHC::Text::TTA_LEFT, color, 0, 18, TRUE, 0);

            // Attack target and coordination level
            // "Atk:%d W:%d"
            OpenSHC::OS::_sprintf(text, s_Atk_d_W_d_005aad58, DAT_GameState.playerDataArray[playerID].attackedPlayerID,
                DAT_GameState.playerDataArray[playerID].aiAttackCoordinationLevel);
            DAT_TextManagerObject.renderInGameTextWithShadow(
                text, x + 302, y, OpenSHC::Text::TTA_LEFT, color, 0, 18, FALSE, 0);

            // fixme: Castle (AIV); the castle ID is passed even for human players, whose format ignores it
            int aivID = DAT_GameState.playerDataArray[playerID].aivID;
            if (DAT_GameState.playerDataArray[playerID].aiType == OpenSHC::AI::AIT_NULL) {
                // "AIV:n/a"
                OpenSHC::OS::_sprintf(text, s_AIV_n_a_005aad50, DAT_AIVState.aivs[aivID].castleID + 1);
            } else {
                // "AIV: %d"
                OpenSHC::OS::_sprintf(text, s_AIV___d_005aad48, DAT_AIVState.aivs[aivID].castleID + 1);
            }
            DAT_TextManagerObject.renderInGameTextWithShadow(
                text, x + 382, y, OpenSHC::Text::TTA_LEFT, color, 0, 18, FALSE, 0);

            // Engineers
            // "E:%d/%d"
            OpenSHC::OS::_sprintf(text, s_E_d_d_005aad40,
                DAT_GameState.playerDataArray[playerID].totalSortieRangedTroops,
                DAT_GameState.playerDataArray[playerID].enemyEncounterCounter
                    + this->aics[aiIndex].SortieUnitRangedMin);
            DAT_TextManagerObject.renderInGameTextWithShadow(
                text, x + 452, y, OpenSHC::Text::TTA_LEFT, color, 0, 18, FALSE, 0);

            // Siege troops (attack troops without engineers): attack ticker in white when not attacking,
            // otherwise the attack force target
            if (DAT_GameState.playerDataArray[playerID].aiPlayerState != 0) {
                // "%d/%d"
                OpenSHC::OS::_sprintf(text, s_perc_d_slash_perc_d_005a2780,
                    DAT_GameState.playerDataArray[playerID].totalAttackTroops
                        - DAT_GameState.playerDataArray[playerID].totalAttackingEngineerTroops,
                    DAT_GameState.playerDataArray[playerID].attackTicker);
                DAT_TextManagerObject.renderInGameTextWithShadow(
                    text, x + 512, y, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_FFFFFF, 0, 18, FALSE, 0);
            } else {
                // "Sg:%d/%d"
                OpenSHC::OS::_sprintf(text, s_Sg_d_d_005aad34,
                    DAT_GameState.playerDataArray[playerID].totalAttackTroops
                        - DAT_GameState.playerDataArray[playerID].totalAttackingEngineerTroops,
                    DAT_GameState.playerDataArray[playerID].currentWaveRandomAttackingStrength
                        + this->aics[aiIndex].AttForceBase);
                DAT_TextManagerObject.renderInGameTextWithShadow(
                    text, x + 512, y, OpenSHC::Text::TTA_LEFT, color, 0, 18, FALSE, 0);
            }

            // Raiding/harassing troops
            // "Hr:%d/%d"
            OpenSHC::OS::_sprintf(text, s_Hr_d_d_005aad28, DAT_GameState.playerDataArray[playerID].totalRaidingTroops,
                this->getCurrentDesiredAttackRaidUnitCount(aiIndex, playerID));
            DAT_TextManagerObject.renderInGameTextWithShadow(
                text, x + 592, y, OpenSHC::Text::TTA_LEFT, color, 0, 18, FALSE, 0);

            // Defensive troops
            // "Df:%d/%d"
            OpenSHC::OS::_sprintf(text, s_Df_d_d_005aad1c, DAT_GameState.playerDataArray[playerID].totalDefensiveTroops,
                this->aics[aiIndex].DefWalls);
            DAT_TextManagerObject.renderInGameTextWithShadow(
                text, x + 657, y, OpenSHC::Text::TTA_LEFT, color, 0, 18, FALSE, 0);
        }
    }

}
}
