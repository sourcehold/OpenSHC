#include "../SFX.func.hpp"

#include "OpenSHC/Globals/DAT_UnitValueLossesPerEnemyPlayer.hpp"

namespace OpenSHC {
namespace Audio {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044ACB0
    // FUNCTION: STRONGHOLDCRUSADER 0x0044AA80
    void SFX::ProcessUnitLossData(int lossValue, int playerID)
    {
        if (lossValue < 0) {
            DAT_UnitValueLossesPerEnemyPlayer[playerID] -= lossValue;
        }
    }

}
}
