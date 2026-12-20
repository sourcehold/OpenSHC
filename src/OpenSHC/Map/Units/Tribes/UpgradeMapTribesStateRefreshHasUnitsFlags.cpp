#include "../Tribes.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"

#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005242C0
        // FUNCTION: STRONGHOLDCRUSADER 0x00523EB0
        void Tribes::UpgradeMapTribesStateRefreshHasUnitsFlags()
        {
            for (int tribeID = 1; tribeID < OPENSHC_MAX_TRIBES; ++tribeID) {
                if (DAT_TribesState.tribes[tribeID].tribeState != 0) {
                    DAT_TribesState.setWhetherTribeContainsAnyUnits(tribeID);
                }
            }
        }

    }
}
}
