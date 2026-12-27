#include "../LandscapeState.func.hpp"

#include "OpenSHC/Map/Rocks.func.hpp"
#include "OpenSHC/Map/Trees.func.hpp"
#include "OpenSHC/IO/PackagedFileMagicNum.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::IO::PackagedFileMagicNum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F40C0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F3D30
    void LandscapeState::upgradeTreesAndRocksForMapVersion(
        PackagedFileMagicNum receivedMapVersion, PackagedFileMagicNum packagerMapVersion)
    {
        OpenSHC::Map::Trees::VersionUpgradeOfCertainTypes();
        OpenSHC::Map::Trees::VersionUpgradeFixFruitTreeOriginsAndSpacing();
        OpenSHC::Map::Rocks::VersionUpgradeRemoveOrphanedRocks();
        if (receivedMapVersion != packagerMapVersion && (int)receivedMapVersion < 165) {
            OpenSHC::Map::Rocks::VersionUpgradeClearRocks2000To3999();
        }
    }

}
}
