#include "../TileMapState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005120F0
    // FUNCTION: STRONGHOLDCRUSADER 0x00511D70
    void TileMapState::upgradeMapFormatLogicLayer(
        PackagedFileMagicNum receivedMapVersion, PackagedFileMagicNum packagerMapVersion)
    {
        OpenSHC::Map::UpgradeMapLogicClearStaleRaisedGatehouseFlags();
        OpenSHC::Map::UpgradeMapLogicRemoveFlatStairs();
        OpenSHC::Map::UpgradeMapLogicCompleteDugMoats();
        if (this->mapSize == 0) {
            this->mapSize = MC_MAP_XY_LIMIT;
        }
        if (receivedMapVersion == packagerMapVersion) {
            return;
        }

        if (receivedMapVersion < 102) {
            OpenSHC::Map::UpgradeMapLogicToVersion_102();
        }
        if (receivedMapVersion < 120) {
            OpenSHC::Map::UpgradeMapLogicToVersion_120();
        }
        if (receivedMapVersion < 125) {
            OpenSHC::Map::UpgradeMapLogicToVersion_125();
        }
        if (receivedMapVersion < 128) {
            OpenSHC::Map::UpgradeMapLogicToVersion_128();
        }
        if (receivedMapVersion < 145) {
            OpenSHC::Map::UpgradeMapLogicToVersion_145();
        }
        if (receivedMapVersion < 147) {
            OpenSHC::Map::UpgradeMapLogicToVersion_147();
        }
    }

}
}
