#include "../Tribes.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/TribesStateConstants.hpp"

#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005241B0
        // FUNCTION: STRONGHOLDCRUSADER 0x00523E30
        void Tribes::UpgradeMapTribesStateTrimHerdSizes()
        {
            for (int tribeID = 1; tribeID < OPENSHC_MAX_TRIBES; ++tribeID) {
                if (DAT_TribesState.tribes[tribeID].tribeState != 0) {
                    if (DAT_TribesState.tribes[tribeID].size > AHSL_MAX_HERD) {
                        DAT_TribesState.trimTribeToSize(tribeID, AHSL_MAX_HERD);
                        DAT_TribesState.tribes[tribeID].herdMinSize = AHSL_TRIMMED_MIN_SIZE;
                        DAT_TribesState.tribes[tribeID].herdMaxSize = AHSL_TRIMMED_MAX_SIZE;
                    } else {
                        DAT_TribesState.tribes[tribeID].herdMinSize
                            = DAT_TribesState.tribes[tribeID].size / AHSL_MIN_SIZE_DIVISOR;
                        DAT_TribesState.tribes[tribeID].herdMaxSize
                            = DAT_TribesState.tribes[tribeID].size * AHSL_MAX_SIZE_MULTIPLIER;
                    }
                    DAT_TribesState.tribes[tribeID].herdSpawnTimer = 0;
                }
            }
        }

    }
}
}
