#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units.func.hpp"
#include "OpenSHC/Map/Units/Tribes.func.hpp"
#include "OpenSHC/IO/PackagedFileMagicNum.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::IO::PackagedFileMagicNum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00526780
        // FUNCTION: STRONGHOLDCRUSADER 0x00526370
        void TribesState::upgradeMapTribesState(
            PackagedFileMagicNum receivedMapVersion, PackagedFileMagicNum packagerMapVersion)
        {
            OpenSHC::Map::Units::Tribes::UpgradeMapTribesStateTrimHerdSizes();
            OpenSHC::Map::Units::Tribes::UpgradeMapTribesStateRefreshHasUnitsFlags();
#ifdef OPENSHC_EXTREME
            if (receivedMapVersion != packagerMapVersion && receivedMapVersion < 171) {
                OpenSHC::Map::Units::Tribes::UpgradeMapTribesStateVersionTo_171();
            }
#endif
            if (receivedMapVersion != packagerMapVersion && receivedMapVersion < 142) {
                OpenSHC::Map::Units::Tribes::UpgradeMapTribesStateVersionTo_142();
            }
        }

    }
}
}
