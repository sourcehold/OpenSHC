#include "../SFX.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentPlayerUnitLosses.hpp"

namespace OpenSHC {
namespace Audio {

    // FUNCTION: STRONGHOLDCRUSADER 0x0044aa70
    void SFX::ProcessUnitValueLoss(int value)
    {
        if (value > 0) {
            DAT_CurrentPlayerUnitLosses::instance += value;
        }
    }

}
}
