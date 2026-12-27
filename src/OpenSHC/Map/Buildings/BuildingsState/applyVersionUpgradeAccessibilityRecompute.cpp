#include "../BuildingsState.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00424320
        // FUNCTION: STRONGHOLDCRUSADER 0x00424310
        void BuildingsState::applyVersionUpgradeAccessibilityRecompute(
            PackagedFileMagicNum param_1, PackagedFileMagicNum param_2)
        {
            this->recomputeAccessibilityForAllBuildings();
        }

    }
}
}
