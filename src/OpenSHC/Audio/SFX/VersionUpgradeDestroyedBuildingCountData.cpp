#include "../SFX.func.hpp"

#include "OpenSHC/Globals/DAT_DestroyedBuildingsCountHistory.hpp"

namespace OpenSHC {
namespace Audio {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044ACD0
    // FUNCTION: STRONGHOLDCRUSADER 0x0044AAA0
    void SFX::VersionUpgradeDestroyedBuildingCountData(int destroyedCount)
    {
        DAT_DestroyedBuildingsCountHistory[0] += destroyedCount;
    }

}
}
