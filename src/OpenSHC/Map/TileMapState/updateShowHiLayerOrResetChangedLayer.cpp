#include "../TileMapState.func.hpp"

#include "OpenSHC/Map/Enums/LoweredViewTransition.hpp"

#include "OpenSHC/Globals/DAT_RotateMapOrPullDownTerrain.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::Enums::LVT_LOWER;
    using OpenSHC::Map::Enums::LVT_NONE;
    using OpenSHC::Map::Enums::LVT_RAISE;
    using OpenSHC::Map::Enums::LVT_SET_LOWERED;
    using OpenSHC::Map::Enums::LVT_SET_NORMAL;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00501DA0
    // FUNCTION: STRONGHOLDCRUSADER 0x00501A20
    void TileMapState::updateShowHiLayerOrResetChangedLayer()
    {
        BOOLEnum importHeight = FALSE;
        this->viewHeightChangeState = 0;
        if (this->refreshCertainTileMap == LVT_NONE) {
            return;
        }

        this->viewHeightTransitionSteps += 1;
        this->refreshCertainTileMap_old = this->refreshCertainTileMap;
        this->isViewFullyRaised = 0;
        for (int row = 0; row < countof(this->heightBasedScreenYOffset); row++) {
            int const loweredOffset = row / 4 + 1;
            int step;
            if (this->refreshCertainTileMap == LVT_LOWER) {
                step = this->heightBasedScreenYOffset[row] - loweredOffset;
            } else if (this->refreshCertainTileMap == LVT_RAISE) {
                step = row - this->heightBasedScreenYOffset[row];
            } else {
                step = 0;
            }
            if (step > 60) {
                step = 30;
            } else if (step > 40) {
                step = 20;
            } else if (step > 30) {
                step = 14;
            } else if (step > 20) {
                step = 8;
            } else if (step > 10) {
                step = 4;
            } else if (step > 6) {
                step = 3;
            } else if (step > 2) {
                step = 2;
            } else if (step > 0) {
                step = 1;
            } else {
                step = 0;
            }

            if (this->refreshCertainTileMap == LVT_SET_LOWERED) {
                this->heightBasedScreenYOffset[row] = loweredOffset;
            } else if (this->refreshCertainTileMap == LVT_SET_NORMAL) {
                this->heightBasedScreenYOffset[row] = row;
            } else if (this->refreshCertainTileMap == LVT_LOWER) {
                this->heightBasedScreenYOffset[row] -= step;
                if (this->heightBasedScreenYOffset[row] > loweredOffset) {
                    importHeight = TRUE;
                }
            } else if (this->refreshCertainTileMap == LVT_RAISE) {
                this->heightBasedScreenYOffset[row] += step;
                if (this->heightBasedScreenYOffset[row] != row) {
                    importHeight = TRUE;
                }
            }
        }

        this->viewHeightChangeState = 1;
        if (!importHeight) {
            if (this->refreshCertainTileMap == LVT_RAISE || this->refreshCertainTileMap == LVT_SET_NORMAL) {
                this->isViewFullyRaised = 1;
            } else {
                this->isViewFullyRaised = 0;
                this->viewHeightChangeState = 2;
            }
            this->refreshCertainTileMap = LVT_NONE;
            this->forceUpdateLogicalAndMiscDisplayLayers = TRUE;
            this->markAllTilesAndSectionsChanged();
            this->viewHeightTransitionSteps = 0;
            DAT_RotateMapOrPullDownTerrain = 1;
            return;
        }
        this->rebuildShowHiLayerFromHeights();
    }

}
}
