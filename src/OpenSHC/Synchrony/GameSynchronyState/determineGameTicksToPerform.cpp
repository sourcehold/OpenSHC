#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/Game/GameMode.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameLoopStopwatch.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MillisecCarry.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00487B40
    // FUNCTION: STRONGHOLDCRUSADER 0x00487A30
    int GameSynchronyState::determineGameTicksToPerform(int currentPlayerSlotID)
    {
        int gameSpeed = DAT_GameCore.gameSpeedLevel;
        if (!gameSpeed) {
            gameSpeed = 40;
            DAT_GameCore.gameSpeedLevel = gameSpeed;
        }
        // compared with TRUE: the original compares with 1 (a truth test loses the match)
        if (DAT_GameCore.isInGame != TRUE) {
            return 0;
        }
        if (this->DAT_GameHalted) {
            return 0;
        }
        if ((this->currentGameMode == Game::GM_SOLITARY)
            || (this->currentGameMode == Game::GM_SKIRMISH_SINGLE_PLAYER)) {
            this->maxPlayerMapTime = DAT_GameCore.mapTimeInTicks;
        } else {
            // Calculate multiplayer game speed.
            DAT_GameCore.gameSpeedMultiplicator = 1;
            gameSpeed = this->skirmishGameSpeedLevel;
            // relativeTickTime through the global, the rest through this: the original stores it at the global's
            // address in all three places
            DAT_GameSynchronyState.relativeTickTime = 0;
            this->computeLatencyAdjustmentFromMatchTimes(currentPlayerSlotID);
            if (this->ticksBehindFastestPlayer < 0) {
                DAT_GameSynchronyState.relativeTickTime = this->ticksBehindFastestPlayer;
            } else {
                if (this->ticksAheadOfSlowestPlayer > 0) {
                    DAT_GameSynchronyState.relativeTickTime = this->ticksAheadOfSlowestPlayer;
                    if (this->ticksAheadOfSlowestPlayer > this->commandDelay + 75) {
                        if ((int)this->farAheadGameSpeed < 1) {
                            this->farAheadGameSpeed = 1;
                        }
                        gameSpeed = (int)this->farAheadGameSpeed;
                        if ((int)this->farAheadGameSpeed > this->skirmishGameSpeedLevel) {
                            gameSpeed = this->skirmishGameSpeedLevel;
                        }
                    } else if (this->ticksAheadOfSlowestPlayer > 5) {
                        gameSpeed = ((5 - this->ticksAheadOfSlowestPlayer) * 2) / 3 + this->skirmishGameSpeedLevel;
                        if (gameSpeed < 15) {
                            gameSpeed = 15;
                        }
                    }
                }
            }
        }
        int tickDuration;
        if (DAT_GameCore.gameSpeedMultiplicator < 0) {
            tickDuration = -1000 / gameSpeed * DAT_GameCore.gameSpeedMultiplicator;
        } else if (DAT_GameCore.gameSpeedMultiplicator > 1) {
            tickDuration = 1000 / gameSpeed / DAT_GameCore.gameSpeedMultiplicator;
        } else {
            tickDuration = 1000 / gameSpeed;
        }
        DAT_MillisecCarry += DAT_GameLoopStopwatch.duration_0x0 - tickDuration;
        int const millisecCarry = DAT_MillisecCarry;
        if (millisecCarry < 0) {
            // Wait
            if (millisecCarry < -tickDuration) {
                DAT_MillisecCarry = millisecCarry + tickDuration;
                return 0;
            }
        } else {
            // Execute game ticks
            if (DAT_GameCore.averageTimePerGameTick > tickDuration && millisecCarry >= tickDuration * 2
                && tickDuration == 1000 / gameSpeed) {
                // Slow down
                DAT_MillisecCarry = 0;
                return 2;
            }
            if (DAT_GameCore.averageTimePerGameTick > (tickDuration * 7) / 10 && millisecCarry >= tickDuration * 2
                && tickDuration == 1000 / gameSpeed) {
                // Slow down
                DAT_MillisecCarry = 0;
                return 3;
            }
            if (millisecCarry > tickDuration * 10) {
                // Cap game ticks per rendering
                DAT_MillisecCarry = 0;
                return 11;
            }
            if (millisecCarry > tickDuration) {
                DAT_MillisecCarry = millisecCarry - (millisecCarry / tickDuration) * tickDuration;
                return millisecCarry / tickDuration + 1;
            }
        }
        return 1;
    }

}
}
