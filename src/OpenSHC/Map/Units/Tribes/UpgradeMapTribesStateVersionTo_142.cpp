#include "../Tribes.func.hpp"

#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"

#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::Units::SomeTribeBehaviorType;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00524180
        // FUNCTION: STRONGHOLDCRUSADER 0x00523E00
        void Tribes::UpgradeMapTribesStateVersionTo_142()
        {
            for (int tribeID = 1; tribeID < OPENSHC_MAX_TRIBES; ++tribeID) {
                if (DAT_TribesState.tribes[tribeID].tribeState != 0
                    && DAT_TribesState.tribes[tribeID].attackWave <= 0) {
                    DAT_TribesState.tribes[tribeID].tribeBehaviorType = 0;
                }
            }
        }

    }
}
}
