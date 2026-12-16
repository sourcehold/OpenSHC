#include "../Units.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"

#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x00523EB0
    void Units::UpgradeMapTribesStateVersionTo_Unknown2()
    {
        for (int tribeID = 1; tribeID < 1250; ++tribeID) {
            if (DAT_TribesState.tribes[tribeID].tribeState != 0) {
                DAT_TribesState.setWhetherTribeContainsAnyUnits(tribeID);
            }
        }
    }

}
}
