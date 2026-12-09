#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/Game/GameMode.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameLoopStopwatch.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MillisecCarry.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADER 0x00487A30
    int GameSynchronyState::determineGameTicksToPerform(int currentPlayerSlotID)
    {
        int gameSpeed = DAT_GameCore::instance.gameSpeedLevel;
        if (!gameSpeed) {
            gameSpeed = 40;
            DAT_GameCore::instance.gameSpeedLevel = gameSpeed;
        }
        // compared with TRUE: the original compares with 1 (a truth test loses the match)
        if (DAT_GameCore::instance.currentlyInGameUnk_0xa4 != TRUE) {
            return 0;
        }
        if (this->DAT_GameHalted) {
            return 0;
        }
        if ((this->currentGameMode == Game::GM_SOLITARY)
            || (this->currentGameMode == Game::GM_SKIRMISH_SINGLE_PLAYER)) {
            this->mapTimeInTicksSinglePlayer = DAT_GameCore::instance.mapTimeInTicks;
        } else {
            // Calculate multiplayer game speed.
            DAT_GameCore::instance.gameSpeedMultiplicator = 1;
            gameSpeed = this->skirmishGameSpeedLevel;
            // relativeTickTime through the global, the rest through this: the original stores it at its absolute
            // address (0x01A1F23C) in all three places
            DAT_GameSynchronyState::instance.relativeTickTime = 0;
            MACRO_CALL_MEMBER(Synchrony::GameSynchronyState_Func::computeLatencyAdjustmentFromMatchTimes, this)(
                currentPlayerSlotID);
            if (this->ticksBehindFastestPlayer < 0) {
                DAT_GameSynchronyState::instance.relativeTickTime = this->ticksBehindFastestPlayer;
            } else {
                if (this->ticksAheadOfSlowestPlayer > 0) {
                    DAT_GameSynchronyState::instance.relativeTickTime = this->ticksAheadOfSlowestPlayer;
                    if (this->ticksAheadOfSlowestPlayer > this->commandDelay + 75) {
                        if ((int)this->unknownIncrementBy40_01 < 1) {
                            this->unknownIncrementBy40_01 = 1;
                        }
                        gameSpeed = (int)this->unknownIncrementBy40_01;
                        if ((int)this->unknownIncrementBy40_01 > this->skirmishGameSpeedLevel) {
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
        if (DAT_GameCore::instance.gameSpeedMultiplicator < 0) {
            tickDuration = -1000 / gameSpeed * DAT_GameCore::instance.gameSpeedMultiplicator;
        } else if (DAT_GameCore::instance.gameSpeedMultiplicator > 1) {
            tickDuration = 1000 / gameSpeed / DAT_GameCore::instance.gameSpeedMultiplicator;
        } else {
            tickDuration = 1000 / gameSpeed;
        }
        DAT_MillisecCarry::instance += DAT_GameLoopStopwatch::instance.duration_0x0 - tickDuration;
        int const millisecCarry = DAT_MillisecCarry::instance;
        if (millisecCarry < 0) {
            // Wait
            if (millisecCarry < -tickDuration) {
                DAT_MillisecCarry::instance = millisecCarry + tickDuration;
                return 0;
            }
        } else {
            // Execute game ticks
            if (DAT_GameCore::instance.averageTimePerGameTick > tickDuration && millisecCarry >= tickDuration * 2
                && tickDuration == 1000 / gameSpeed) {
                // Slow down
                DAT_MillisecCarry::instance = 0;
                return 2;
            }
            if (DAT_GameCore::instance.averageTimePerGameTick > (tickDuration * 7) / 10
                && millisecCarry >= tickDuration * 2 && tickDuration == 1000 / gameSpeed) {
                // Slow down
                DAT_MillisecCarry::instance = 0;
                return 3;
            }
            if (millisecCarry > tickDuration * 10) {
                // Cap game ticks per rendering
                DAT_MillisecCarry::instance = 0;
                return 11;
            }
            if (millisecCarry > tickDuration) {
                DAT_MillisecCarry::instance = millisecCarry - (millisecCarry / tickDuration) * tickDuration;
                return millisecCarry / tickDuration + 1;
            }
        }
        return 1;
    }

}
}
