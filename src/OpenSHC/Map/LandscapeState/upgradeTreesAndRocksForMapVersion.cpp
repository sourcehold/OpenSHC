#include "../LandscapeState.func.hpp"

#include "OpenSHC/Map/Rocks.func.hpp"
#include "OpenSHC/Map/Trees.func.hpp"
#include "OpenSHC/IO/PackagedFileMagicNum.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::IO::PackagedFileMagicNum;

    // FUNCTION: STRONGHOLDCRUSADER 0x004F3D30
    void LandscapeState::upgradeTreesAndRocksForMapVersion(
        PackagedFileMagicNum receivedMapVersion, PackagedFileMagicNum packagerMapVersion)
    {
        MACRO_CALL(OpenSHC::Map::Trees_Func::VersionUpgradeOfCertainTypes)();
        MACRO_CALL(OpenSHC::Map::Trees_Func::VersionUpgradeFixTrees2)();
        MACRO_CALL(OpenSHC::Map::Rocks_Func::VersionUpgradeRemoveCertainRockTypesUnk)();
        if (receivedMapVersion != packagerMapVersion && (int)receivedMapVersion < 165) {
            MACRO_CALL(OpenSHC::Map::Rocks_Func::UpgradeRemoveRocksBeyond1000)();
        }
    }

}
}
