#include "../BuildingsState.func.hpp"

#include "OpenSHC/Map/TileMapState.func.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0040F500
        // FUNCTION: STRONGHOLDCRUSADER 0x0040F4F0
        void BuildingsState::refreshAllBuildingTileDisplays()
        {
            for (int buildingID = 1; buildingID < this->maxBuildingsCount; ++buildingID) {
                if (this->buildings[buildingID].logicalState != 0) {
                    DAT_TileMapState.clearBuildingDisplayFlagsAndEntities(buildingID, 0);
                    DAT_TileMapState.setMiscDisplayLayer(buildingID);
                }
            }
        }

    }
}
}
