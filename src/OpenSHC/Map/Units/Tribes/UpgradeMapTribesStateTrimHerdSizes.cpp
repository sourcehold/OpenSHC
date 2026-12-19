#include "../Tribes.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/TribesConstants.hpp"

#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x00523E30
        void Tribes::UpgradeMapTribesStateTrimHerdSizes()
        {
            for (int tribeID = 1; tribeID < 1250; ++tribeID) {
                if (DAT_TribesState.tribes[tribeID].tribeState != 0) {
                    if (DAT_TribesState.tribes[tribeID].size > OpenSHC::Map::Units::Tribes::HSLT_MAX_SIZE) {
                        DAT_TribesState.trimTribeToSize(tribeID, OpenSHC::Map::Units::Tribes::HSLT_MAX_SIZE);
                        DAT_TribesState.tribes[tribeID].herdMinSize = OpenSHC::Map::Units::Tribes::HSLT_MIN_HERD_SIZE;
                        DAT_TribesState.tribes[tribeID].herdMaxSize = OpenSHC::Map::Units::Tribes::HSLT_MAX_HERD_SIZE;
                    } else {
                        DAT_TribesState.tribes[tribeID].herdMinSize = DAT_TribesState.tribes[tribeID].size / 2;
                        DAT_TribesState.tribes[tribeID].herdMaxSize = DAT_TribesState.tribes[tribeID].size * 2;
                    }
                    DAT_TribesState.tribes[tribeID].herdSpawnTimer = 0;
                }
            }
        }

    }
}
}
