#include "../EntityState.func.hpp"

#include "OpenSHC/Map/Entities.func.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00408780
        // FUNCTION: STRONGHOLDCRUSADER 0x00408770
        void EntityState::handleMapVersionUpgrade(
            PackagedFileMagicNum receivedMapVersion, PackagedFileMagicNum packagerMapVersion)
        {
            if (DAT_GameSynchronyState.currentGameMode != Game::GM_SOLITARY) {
                OpenSHC::Map::Entities::VersionUpgradeDeleteSeagull();
            }
            if (receivedMapVersion == packagerMapVersion) {
                return;
            }
            if (receivedMapVersion == 100) {
                OpenSHC::Map::Entities::VersionUpgradeSetCurrentEntityID3000();
            }
            if (receivedMapVersion < 145) {
                OpenSHC::Map::Entities::VersionUpgradeSetFlagEntityColor();
            }
            if (receivedMapVersion < 160) {
                OpenSHC::Map::Entities::VersionUpgradeFirst25Entities();
            }
        }

    }
}
}
