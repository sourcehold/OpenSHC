#include "../Tribes.func.hpp"

#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"

#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::Units::SomeTribeBehaviorType;

        // FUNCTION: STRONGHOLDCRUSADER 0x00523E00
        void Tribes::UpgradeMapTribesStateVersionTo_142()
        {
            for (int tribeID = 1; tribeID < 1250; ++tribeID) {
                if (DAT_TribesState::instance.tribes[tribeID].tribeState != 0
                    && DAT_TribesState::instance.tribes[tribeID].attackWave <= 0) {
                    DAT_TribesState::instance.tribes[tribeID].tribeBehaviorType = 0;
                }
            }
        }

    }
}
}
