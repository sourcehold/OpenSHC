#include "../Tribes.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"

#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADER 0x00523E30
        void Tribes::UpgradeMapTribesStateVersionTo_Unknown1()
        {
            for (int tribeID = 1; tribeID < 1250; ++tribeID) {
                if (DAT_TribesState.tribes[tribeID].tribeState != 0) {
                    if (DAT_TribesState.tribes[tribeID].size > 30) {
                        DAT_TribesState.trimTribeToSize(tribeID, 30);
                        DAT_TribesState.tribes[tribeID].herdMinSize = 15;
                        DAT_TribesState.tribes[tribeID].herdMaxSize = 60;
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
