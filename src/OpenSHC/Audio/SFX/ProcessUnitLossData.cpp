#include "../SFX.func.hpp"

#include "OpenSHC/Globals/DAT_UnitValueLossesPerEnemyPlayer.hpp"

namespace OpenSHC {
namespace Audio {

    // FUNCTION: STRONGHOLDCRUSADER 0x0044AA80
    void SFX::ProcessUnitLossData(int lossValue, int playerID)
    {
        if (lossValue < 0) {
            DAT_UnitValueLossesPerEnemyPlayer::instance[playerID] -= lossValue;
        }
    }

}
}
