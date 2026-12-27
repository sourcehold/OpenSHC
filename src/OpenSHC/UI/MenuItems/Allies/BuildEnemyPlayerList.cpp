#include "../Allies.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"

#include "OpenSHC/Globals/DAT_EnemyArrayIndex.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_RequestedGoodsByWhoArray.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AC7C0
        // FUNCTION: STRONGHOLDCRUSADER 0x004AC650
        void Allies::BuildEnemyPlayerList()
        {
            // Lists up to 6 players in the game on another team; after the first 400 ticks only those with a lord.
            int const team = DAT_GameState.mapAndTime.playerTeams[DAT_GameSynchronyState.currentPlayerSlotID];
            DAT_EnemyArrayIndex = 0;
            for (int player = 1; player < 9; ++player) {
                if (player != DAT_GameSynchronyState.currentPlayerSlotID
                    && (DAT_GameSynchronyState.currentPlayerFullIDArray[player] != -1
                        || DAT_GameSynchronyState.currentAIArray[player] != 0)
                    && ((int)(DAT_GameCore.mapTimeInTicks - DAT_GameCore.section1127) <= 400
                        || DAT_UnitsState.getAliveLordForPlayer(player) != 0)
                    && team != DAT_GameState.mapAndTime.playerTeams[player]) {
                    DAT_RequestedGoodsByWhoArray[DAT_EnemyArrayIndex + 1] = player;
                    ++DAT_EnemyArrayIndex;
                    if (DAT_EnemyArrayIndex >= 6) {
                        return;
                    }
                }
            }
        }

    }
}
}
