#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/string-macros.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00488650
    // FUNCTION: STRONGHOLDCRUSADER 0x00488540
    void GameSynchronyState::renderDebugDataNetwork(int x, int y, int width, int height)
    {
        int const left = x + 2;
        // "Packets in: "
        DAT_TextManagerObject.renderTextToScreen(
            S_PACKETS_IN__005A7488, left, y, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            this->packetsReceived, left, y, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        // "Chores used: "
        DAT_TextManagerObject.renderTextToScreen(
            S_CHORES_USED__005A7478, left + 10, y, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            this->getGameCommandArrayIndex(), left + 10, y, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        // " Adv: "
        DAT_TextManagerObject.renderTextToScreen(
            S_ADV__005A7470, left + 20, y, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(this->DAT_LagIndicatorPerPlayer[1], left + 20, y,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(this->DAT_LagIndicatorPerPlayer[2], left + 25, y,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        int const column3 = left + 30;
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            this->DAT_LagIndicatorPerPlayer[3], column3, y, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        int const column4 = left + 35;
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            this->DAT_LagIndicatorPerPlayer[4], column4, y, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        // One counter for the three player rows: a counter per loop swaps two stack slots.
        int player;
        // "Timings "
        DAT_TextManagerObject.renderTextToScreen(
            S_TIMINGS_005A7464, left, y + 14, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        for (player = 1; player < 9; ++player) {
            if (this->currentPlayerFullIDArray[player] != -1) {
                // " p"
                DAT_TextManagerObject.renderTextToScreen(
                    S_P_005A7460, left, y + 14, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
                DAT_TextManagerObject.renderNumberToScreenWithBlend(
                    player, left, y + 14, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
                // ":"
                DAT_TextManagerObject.renderTextToScreen(
                    S___005A745C, left, y + 14, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
                DAT_TextManagerObject.renderNumberToScreenWithBlend(
                    this->matchTimes[player], left, y + 14, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            }
        }
        uint relativeTimeColor;
        if (this->relativeTickTime < 0) {
            relativeTimeColor = Rendering::Colors::COL_0000FF;
        } else {
            relativeTimeColor = Rendering::Colors::COL_0080FF;
        }
        // "Relative time: "
        DAT_TextManagerObject.renderTextToScreen(
            S_RELATIVE_TIME__005A744C, left, y + 28, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            this->relativeTickTime, left, y + 28, Text::TTA_LEFT, relativeTimeColor, 18, TRUE, 0);
        // " Logical speed: "
        DAT_TextManagerObject.renderTextToScreen(
            S_LOGICAL_SPEED__005A7438, left + 150, y + 28, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_GameCore.gameTicksThisLoop, left + 150, y + 28,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        // Each hash is shown by its low 12 bits.
        // "Crcs "
        DAT_TextManagerObject.renderTextToScreen(
            S_CRCS_005A7430, left, y + 42, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        for (player = 1; player < 9; ++player) {
            if (this->currentPlayerFullIDArray[player] != -1) {
                // " p"
                DAT_TextManagerObject.renderTextToScreen(
                    S_P_005A7460, left, y + 42, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
                DAT_TextManagerObject.renderNumberToScreenWithBlend(
                    player, left, y + 42, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
                // ":"
                DAT_TextManagerObject.renderTextToScreen(
                    S___005A745C, left, y + 42, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
                DAT_TextManagerObject.renderNumberToScreenWithBlend(this->HASH_HashTotal[player] & 0xfff, left, y + 42,
                    Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            }
        }
        // "Crc times "
        DAT_TextManagerObject.renderTextToScreen(
            S_CRC_TIMES_005A7424, left, y + 56, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        for (player = 1; player < 9; ++player) {
            if (this->currentPlayerFullIDArray[player] != -1) {
                // " p"
                DAT_TextManagerObject.renderTextToScreen(
                    S_P_005A7460, left, y + 56, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
                DAT_TextManagerObject.renderNumberToScreenWithBlend(
                    player, left, y + 56, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
                // ":"
                DAT_TextManagerObject.renderTextToScreen(
                    S___005A745C, left, y + 56, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
                DAT_TextManagerObject.renderNumberToScreenWithBlend(this->DAT_PlayerMatchTimes[player], left, y + 56,
                    Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
            }
        }
        if (this->syncStatus != 0) {
            // "GAME SPLINTERED - Resyncing"
            DAT_TextManagerObject.renderTextToScreen(S_GAME_SPLINTERED___RESYNCING_005A7408, left, y + 70,
                Text::TTA_LEFT, Rendering::Colors::COL_0000FF, 17, FALSE, 0);
        } else if (this->DAT_GameHalted != 0) {
            // "GAME SPLINTERED "
            DAT_TextManagerObject.renderTextToScreen(
                S_GAME_SPLINTERED_005A73F4, left, y + 70, Text::TTA_LEFT, Rendering::Colors::COL_0000FF, 17, FALSE, 0);
        } else {
            // "Game in sync"
            DAT_TextManagerObject.renderTextToScreen(
                S_GAME_IN_SYNC_005A73E4, left, y + 70, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 17, FALSE, 0);
        }
        // The local player's hash per domain, again by its low 12 bits.
        // "CHI:"
        DAT_TextManagerObject.renderTextToScreen(
            S_CHI__005A73DC, left, y + 98, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[0] & 0xfff, left, y + 98,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 19, TRUE, 0);
        // "  STR:"
        DAT_TextManagerObject.renderTextToScreen(
            S_STR__005A73D4, left, y + 98, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 19, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[1] & 0xfff, left, y + 98,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 19, TRUE, 0);
        // "  VEG:"
        DAT_TextManagerObject.renderTextToScreen(
            S_VEG__005A73CC, left, y + 98, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 19, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[2] & 0xfff, left, y + 98,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 19, TRUE, 0);
        // "  TRI:"
        DAT_TextManagerObject.renderTextToScreen(
            S_TRI__005A73C4, left, y + 98, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 19, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[3] & 0xfff, left, y + 98,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 19, TRUE, 0);
        // "  PLA:"
        DAT_TextManagerObject.renderTextToScreen(
            S_PLA__005A73BC, left, y + 98, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 19, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[4] & 0xfff, left, y + 98,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 19, TRUE, 0);
        // "GAM:"
        DAT_TextManagerObject.renderTextToScreen(
            S_GAM__005A73B4, left, y + 98, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 19, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[5] & 0xfff, left, y + 98,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 19, TRUE, 0);
        // "  LAY:"
        DAT_TextManagerObject.renderTextToScreen(
            S_LAY__005A73AC, left, y + 112, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 19, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[6] & 0xfff, left, y + 112,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 19, TRUE, 0);
        // "  FLY:"
        DAT_TextManagerObject.renderTextToScreen(
            S_FLY__005A73A4, left, y + 112, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 19, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[7] & 0xfff, left, y + 112,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 19, TRUE, 0);
        // "  MOAT:"
        DAT_TextManagerObject.renderTextToScreen(
            S_MOAT__005A739C, left, y + 112, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 19, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[8] & 0xfff, left, y + 112,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 19, TRUE, 0);
        // "  TELE:"
        DAT_TextManagerObject.renderTextToScreen(
            S_TELE__005A7394, left, y + 112, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 19, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[9] & 0xfff, left, y + 112,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 19, TRUE, 0);
        // "  PIDI:"
        DAT_TextManagerObject.renderTextToScreen(
            S_PIDI__005A738C, left, y + 112, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 19, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[10] & 0xfff, left, y + 112,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 19, TRUE, 0);
        // "  ZONE:"
        DAT_TextManagerObject.renderTextToScreen(
            S_ZONE__005A7384, left, y + 112, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 19, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            this->HASH_PartialHashPerPlayer.player[this->currentPlayerSlotID].domain[11] & 0xfff, left, y + 112,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 19, TRUE, 0);
        // "Chimps: "
        DAT_TextManagerObject.renderTextToScreen(
            S_CHIMPS__005A7378, left, y + 126, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            DAT_UnitsState.unitCount, left, y + 126, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        // "Structs: "
        DAT_TextManagerObject.renderTextToScreen(
            S_STRUCTS__005A736C, left, y + 126, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            DAT_BuildingsState.structCount, left, y + 126, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        // "id_count: "
        DAT_TextManagerObject.renderTextToScreen(
            S_ID_COUNT__005A7360, left, y + 126, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_GameCore.uniqueGameObjectTracker, left, y + 126,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        // "random no: "
        DAT_TextManagerObject.renderTextToScreen(
            S_RANDOM_NO__005A7354, left, y + 126, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            SEC_RNG.currentNumber2, left, y + 126, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        // "chore_latency: "
        DAT_TextManagerObject.renderTextToScreen(
            S_CHORE_LATENCY__005A7344, left, y + 140, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            this->commandDelay, left, y + 140, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        // "pending_chores: "
        DAT_TextManagerObject.renderTextToScreen(
            S_PENDING_CHORES__005A7330, left, y + 140, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(this->getPendingGameCommandsCount(), left, y + 140,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        // "cl time_diff: "
        DAT_TextManagerObject.renderTextToScreen(
            S_CL_TIME_DIFF__005A7320, left, y + 154, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            this->clTimeDiff, left, y + 154, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        // "Clans: "
        DAT_TextManagerObject.renderTextToScreen(
            S_CLANS__005A7318, left, y + 154, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            DAT_TribesState.clans, left, y + 154, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        // "Battle Level: "
        DAT_TextManagerObject.renderTextToScreen(
            S_BATTLE_LEVEL__005A7308, left, y + 168, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, FALSE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            DAT_GameCore.battleLevel, left, y + 168, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        // ", "
        DAT_TextManagerObject.renderTextToScreen(
            S___005A7304, left, y + 168, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            DAT_GameCore.battleLevel2, left, y + 168, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        // The game mode is read through the global instance, as in the original.
        // "Multi Op: "
        DAT_TextManagerObject.renderTextToScreen(
            S_MULTI_OP__005A72F8, column3, y + 168, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_GameSynchronyState.currentGameMode, column3, y + 168,
            Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
        // "GT: "
        DAT_TextManagerObject.renderTextToScreen(
            S_GT__005A72F0, column4, y + 168, Text::TTA_LEFT, Rendering::Colors::COL_FFFFFF, 18, TRUE, 0);
        DAT_TextManagerObject.renderNumberToScreenWithBlend(
            DAT_GameCore.gameMode_2, column4, y + 168, Text::TTA_LEFT, Rendering::Colors::COL_0080FF, 18, TRUE, 0);
    }

}
}
