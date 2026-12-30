#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/UnitsStateConstants.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x005311F0
        int UnitsState::computeDamageFearFactorBonus(int damage, int playerID)
        {
            return ((DAT_GameState.playerDataArray[playerID].fearFactorLevel + FFDM_LEVEL_OFFSET) * damage
                       * FFDM_PERCENT_PER_LEVEL)
                / 100;
        }

    }
}
}
