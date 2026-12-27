#include "../AICState.func.hpp"

#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/TrailType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D14F0
    // FUNCTION: STRONGHOLDCRUSADER 0x004D12A0
    int AICState::getCurrentDesiredAttackRaidUnitCount(int aiType, int playerID)
    {
        if (DAT_GameCore.gameMode_2 == Game::GM_SKIRMISH_AND_MULTIPLAYER && DAT_GameCore.isSkirmishTrail == TRUE
            && DAT_GameCore.currentTrailType == Game::TT_EXTREME)
            return (DAT_GameState.playerDataArray[playerID].currentAttackRaidParameter
                       + this->aics[aiType].RaidUnitsBase)
                * AETF_NUMERATOR / AETF_DENOMINATOR;
        return DAT_GameState.playerDataArray[playerID].currentAttackRaidParameter + this->aics[aiType].RaidUnitsBase;
    }
}
}
