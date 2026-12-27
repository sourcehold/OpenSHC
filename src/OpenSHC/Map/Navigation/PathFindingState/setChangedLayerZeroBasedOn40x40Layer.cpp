#include "../PathFindingState.func.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // Clears ChangedLayer on the visible tiles of every 40x40 section marked in mapping40x40 within the dirty
        // section bounds, then empties the bounds. With flag (or field_0x28) set it instead resets the bounds to the
        // whole map.
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0049B0C0
        // FUNCTION: STRONGHOLDCRUSADER 0x0049AF50
        void PathFindingState::setChangedLayerZeroBasedOn40x40Layer(uint flag_and_offset)
        {
            if (this->field_0x28 != 0 || flag_and_offset != 0) {
                this->field_0x28 = 0;
                this->dirtyMinY = 0;
                this->yLimit = 399;
                DAT_TileMapState.dirtySectionMinRow = 0;
                DAT_TileMapState.dirtySectionMaxRow = 39;
                DAT_TileMapState.dirtySectionMinColumn = 0;
                DAT_TileMapState.dirtySectionMaxColumn = 39;
                return;
            }
            for (int sectionY = DAT_TileMapState.dirtySectionMinRow; sectionY <= DAT_TileMapState.dirtySectionMaxRow;
                ++sectionY) {
                for (int sectionX = DAT_TileMapState.dirtySectionMinColumn;
                    sectionX <= DAT_TileMapState.dirtySectionMaxColumn; ++sectionX) {
                    if (DAT_TileMapState.mapping40x40[sectionY][sectionX] == 0) {
                        continue;
                    }
                    DAT_TileMapState.mapping40x40[sectionY][sectionX] = 0;
                    for (int dy = 0; dy < 10; ++dy) {
                        int const y = sectionY * 10 + dy;
                        for (int dx = 0; dx < 10; ++dx) {
                            int const x = sectionX * 10 + dx;
                            if (x >= 0 && x < 400 && y >= 0 && y < 400
                                && DAT_ViewportRenderState.validTiles[y * 400 + x] != 0) {
                                DAT_TileMapState
                                    .ChangedLayer[DAT_ViewportRenderState.translationMatrix[y].addXgetTile + x] = 0;
                            }
                        }
                    }
                }
            }
            this->dirtyMinY = 1000;
            this->yLimit = 0;
            DAT_TileMapState.dirtySectionMinRow = 1000;
            DAT_TileMapState.dirtySectionMaxRow = 0;
            DAT_TileMapState.dirtySectionMinColumn = 1000;
            DAT_TileMapState.dirtySectionMaxColumn = 0;
        }

    }
}
}
