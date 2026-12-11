#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADER 0x0048C7B0
    BOOLEnum GameSynchronyState::reorderTeamsAndPositions()
    {
        int placed[9];
        int teamSizes[5];
        int playerCount = 0;
        for (int slot = 1; slot < 9; slot++) {
            this->DAT_RoundTableOrderArray[slot] = 0;
            placed[slot] = 0;
        }
        teamSizes[0] = 0;
        teamSizes[1] = 0;
        teamSizes[2] = 0;
        teamSizes[3] = 0;
        teamSizes[4] = 0;
        for (int slot = 1; slot < 9; slot++) {
            if (DAT_GameSynchronyState::instance.currentPlayerFullIDArray[slot] == -1
                && !(DAT_GameSynchronyState::instance.currentPlayerFullIDArray[slot] == -1
                    && DAT_GameSynchronyState::instance.currentAIArray[slot] != 0)) {
                this->DAT_PlayerGroupArray[slot] = -1;
            } else {
                if (this->DAT_PlayerGroupArray[slot] < 0) {
                    this->DAT_PlayerGroupArray[slot] = 0;
                }
                int team = this->DAT_PlayerGroupArray[slot];
                teamSizes[team]++;
                if (team != 0) {
                    teamSizes[0]++;
                }
                playerCount++;
            }
        }
        for (int team = 1; team <= 4; team++) {
            int teamSize = teamSizes[team];
            if (teamSize >= 1) {
                if (teamSize == teamSizes[0]) {
                    for (int slot = 1; slot < 9; slot++) {
                        if (this->DAT_PlayerGroupArray[slot] >= 0) {
                            this->DAT_PlayerGroupArray[slot] = 0;
                        }
                    }
                    teamSizes[team] = 0;
                    break;
                }
                if (teamSize == 1) {
                    for (int slot = 1; slot < 9; slot++) {
                        if (this->DAT_PlayerGroupArray[slot] == team) {
                            this->DAT_PlayerGroupArray[slot] = 0;
                        }
                    }
                    teamSizes[team] = 0;
                }
            }
        }
        for (int team = 1; team <= 3; team++) {
            if (teamSizes[team] == 0 && teamSizes[team + 1] != 0) {
                for (int slot = 1; slot < 9; slot++) {
                    if (this->DAT_PlayerGroupArray[slot] > team) {
                        this->DAT_PlayerGroupArray[slot]--;
                    }
                }
                for (int nextTeam = team + 1; nextTeam <= 4; nextTeam++) {
                    teamSizes[nextTeam - 1] = teamSizes[nextTeam];
                }
            }
        }
        for (int order = 1; order <= playerCount; order++) {
            int bestSlot = -1;
            int bestTeam = -1;
            for (int slot = 1; slot < 9; slot++) {
                if (this->DAT_PlayerGroupArray[slot] >= 0 && placed[slot] == 0) {
                    int team = this->DAT_PlayerGroupArray[slot];
                    if (team == 0) {
                        team = 10;
                    }
                    if (team < bestTeam || bestSlot == -1) {
                        bestSlot = slot;
                        bestTeam = team;
                    }
                }
            }
            if (bestSlot < 0) {
                break;
            }
            DAT_GameSynchronyState::instance.DAT_RoundTableOrderArray[order] = bestSlot;
            placed[bestSlot] = 1;
        }
        if (DAT_GameSynchronyState::instance.currentGameMode != Game::GM_SKIRMISH_SINGLE_PLAYER
            && DAT_GameSynchronyState::instance.isHost) {
            MACRO_CALL_MEMBER(Synchrony::GameSynchronyState_Func::queueCommand, DAT_GameSynchronyState::ptr)(
                (Synchrony::GameCommandType)110);
            MACRO_CALL_MEMBER(Synchrony::GameSynchronyState_Func::queueCommand, DAT_GameSynchronyState::ptr)(
                Synchrony::GCT_HOST_ANNOUNCE_TEAMS_AND_POSITIONS);
        }
        return TRUE;
    }

}
}
