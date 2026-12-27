#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004A60D0
        // FUNCTION: STRONGHOLDCRUSADER 0x004A5F60
        void PathFindingState::updatePathLinkageLayerForEachBuildingAtEachTile()
        {
            for (int tileIndex = 0; tileIndex < Map::MC_MAP_TILES_COUNT; ++tileIndex) {
                this->computePathLinkageAtTile(
                    DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tileIndex], tileIndex);
            }
        }

    }
}
}
