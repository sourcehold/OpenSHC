#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units.func.hpp"
#include "OpenSHC/Map/Units/Tribes.func.hpp"
#include "OpenSHC/IO/PackagedFileMagicNum.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::IO::PackagedFileMagicNum;

        // FUNCTION: STRONGHOLDCRUSADER 0x00526370
        void TribesState::upgradeMapTribesState(
            PackagedFileMagicNum receivedMapVersion, PackagedFileMagicNum packagerMapVersion)
        {
            OpenSHC::Map::Units::Tribes::UpgradeMapTribesStateVersionTo_Unknown1();
            OpenSHC::Map::Units::Tribes::UpgradeMapTribesStateVersionTo_Unknown2();
            if (receivedMapVersion != packagerMapVersion && receivedMapVersion < 142) {
                OpenSHC::Map::Units::Tribes::UpgradeMapTribesStateVersionTo_142();
            }
        }

    }
}
}
