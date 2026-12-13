#include "../PathFindingState.func.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // Clears ChangedLayer on the visible tiles of every 40x40 section marked in mapping40x40 within the dirty
        // section bounds, then empties the bounds. With flag (or field_0x28) set it instead resets the bounds to the
        // whole map.
        // FUNCTION: STRONGHOLDCRUSADER 0x0049AF50
        void PathFindingState::setChangedLayerZeroBasedOn40x40Layer(uint flag_and_offset)
        {
            if (this->field_0x28 != 0 || flag_and_offset != 0) {
                this->field_0x28 = 0;
                this->mappingYRelated = 0;
                this->yLimit = 399;
                DAT_TileMapState::instance.someIndex = 0;
                DAT_TileMapState::instance.someLimit = 39;
                DAT_TileMapState::instance.someYLike = 0;
                DAT_TileMapState::instance.someYLikeLimit = 39;
                return;
            }
            for (int sectionY = DAT_TileMapState::instance.someIndex; sectionY <= DAT_TileMapState::instance.someLimit;
                ++sectionY) {
                for (int sectionX = DAT_TileMapState::instance.someYLike;
                    sectionX <= DAT_TileMapState::instance.someYLikeLimit; ++sectionX) {
                    if (DAT_TileMapState::instance.mapping40x40[sectionY][sectionX] == 0) {
                        continue;
                    }
                    DAT_TileMapState::instance.mapping40x40[sectionY][sectionX] = 0;
                    for (int dy = 0; dy < 10; ++dy) {
                        int const y = sectionY * 10 + dy;
                        for (int dx = 0; dx < 10; ++dx) {
                            int const x = sectionX * 10 + dx;
                            if (x >= 0 && x < 400 && y >= 0 && y < 400
                                && DAT_ViewportRenderState::instance.DAT_BinaryTileMap400x400[y * 400 + x] != 0) {
                                DAT_TileMapState::instance
                                    .ChangedLayer[DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile
                                        + x] = 0;
                            }
                        }
                    }
                }
            }
            this->mappingYRelated = 1000;
            this->yLimit = 0;
            DAT_TileMapState::instance.someIndex = 1000;
            DAT_TileMapState::instance.someLimit = 0;
            DAT_TileMapState::instance.someYLike = 1000;
            DAT_TileMapState::instance.someYLikeLimit = 0;
        }

    }
}
}
