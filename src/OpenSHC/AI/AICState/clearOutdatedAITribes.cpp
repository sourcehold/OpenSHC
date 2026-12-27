#include "../AICState.func.hpp"

#include "OpenSHC/AI/AIType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CFAC0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CF870
    void AICState::clearOutdatedAITribes(int playerID)
    {
        if (DAT_GameState.playerDataArray[playerID].aiType == OpenSHC::AI::AIT_NULL)
            return;

        for (int i = 0; i < 11; i++) {
            if (i == 8)
                continue;

            int const tribeCount = DAT_SkirmishDefinedData.MaxBreachTribes[i].tribeCount;
            int const tribeType = DAT_SkirmishDefinedData.MaxBreachTribes[i].tribeType;
            for (int j = 0; j < tribeCount; j++) {
                int const tribeID = DAT_GameState.playerDataArray[playerID].aiTribeIDs[tribeType + j];
                if (tribeID == 0)
                    continue;
                if (DAT_TribesState.tribes[tribeID].uid
                    == DAT_GameState.playerDataArray[playerID].aiTribeUIDs[j + tribeType])
                    continue;

                DAT_GameState.playerDataArray[playerID].aiTribeIDs[tribeType + j] = 0;
                DAT_GameState.playerDataArray[playerID].aiTribeUIDs[j + tribeType] = 0;
            }
        }
    }

}
}
