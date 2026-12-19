#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADER 0x004A5F60
        void PathFindingState::updatePathLinkageLayerForEachBuildingAtEachTile()
        {
            for (int tileIndex = 0; tileIndex < Map::MC_MAP_TILES_COUNT; ++tileIndex) {
                this->updatePathLinkageLayerBasedOnBuildingsUnk(
                    DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tileIndex], tileIndex);
            }
        }

    }
}
}
