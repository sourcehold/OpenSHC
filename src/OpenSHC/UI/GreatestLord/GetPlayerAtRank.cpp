#include "../GreatestLord.func.hpp"

#include "OpenSHC/Audio/SFX.func.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044B990
    // FUNCTION: STRONGHOLDCRUSADER 0x0044B760
    int GreatestLord::GetPlayerAtRank(int rankingPosition)
    {
        int ranking[9] = { -1, -1, -1, -1, -1, -1, -1, -1, -1 };
        for (int playerID = 0; playerID < countof(DAT_GameSynchronyState.currentPlayerFullIDArray); ++playerID) {
            // isAIPlayer(playerID) || the full-ID test: the original inlines isAIPlayer
            if ((DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] == -1
                    && DAT_GameSynchronyState.currentAIArray[playerID] != 0)
                || DAT_GameSynchronyState.currentPlayerFullIDArray[playerID] != -1) {
                int const rank = OpenSHC::Audio::SFX::ComputePlayerRanking(playerID);
                ranking[rank] = playerID;
            }
        }
        return ranking[rankingPosition + 1];
    }

}
}
