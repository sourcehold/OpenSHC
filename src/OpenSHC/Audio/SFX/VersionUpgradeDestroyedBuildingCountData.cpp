#include "../SFX.func.hpp"

#include "OpenSHC/Globals/DAT_DestroyedBuildingsCountHistory.hpp"

namespace OpenSHC {
namespace Audio {

    // FUNCTION: STRONGHOLDCRUSADER 0x0044AAA0
    void SFX::VersionUpgradeDestroyedBuildingCountData(int destroyedCount)
    {
        DAT_DestroyedBuildingsCountHistory::instance[0] += destroyedCount;
    }

}
}
