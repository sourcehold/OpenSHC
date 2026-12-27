#include "../Allies.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"

#include "OpenSHC/Globals/DAT_AlliesCount.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LastTeamMemberIndex.hpp"
#include "OpenSHC/Globals/DAT_SomeTeamMemberPlayerIDArray.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AC6E0
        // FUNCTION: STRONGHOLDCRUSADER 0x004AC570
        void Allies::RecalculateAllies()
        {
            if ((int)DAT_GameCore.mapTimeInTicks - (int)DAT_GameCore.section1127 > 400
                && DAT_UnitsState.getAliveLordForPlayer(DAT_GameSynchronyState.currentPlayerSlotID) == 0) {
                DAT_AlliesCount = 0;
                return;
            }
            int const team = DAT_GameState.mapAndTime.playerTeams[DAT_GameSynchronyState.currentPlayerSlotID];
            DAT_AlliesCount = 0;
            for (int player = 1; player < countof(DAT_GameSynchronyState.currentPlayerFullIDArray); ++player) {
                if (player == DAT_GameSynchronyState.currentPlayerSlotID) {
                    continue;
                }
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[player] == -1
                    && DAT_GameSynchronyState.currentAIArray[player] == 0) {
                    continue;
                }
                if ((int)DAT_GameCore.mapTimeInTicks - (int)DAT_GameCore.section1127 > 400
                    && DAT_UnitsState.getAliveLordForPlayer(player) == 0) {
                    continue;
                }
                if (team != DAT_GameState.mapAndTime.playerTeams[player]) {
                    continue;
                }
                DAT_SomeTeamMemberPlayerIDArray[DAT_AlliesCount] = player;
                DAT_AlliesCount += 1;
                if (DAT_AlliesCount >= 6) {
                    break;
                }
            }
            if ((int)DAT_LastTeamMemberIndex >= DAT_AlliesCount) {
                DAT_LastTeamMemberIndex = DAT_AlliesCount - 1;
            }
            if ((int)DAT_LastTeamMemberIndex < 0) {
                DAT_LastTeamMemberIndex = 0;
            }
        }

    }
}
}
