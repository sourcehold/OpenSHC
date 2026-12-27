#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004972F0
        // FUNCTION: STRONGHOLDCRUSADER 0x00497180
        dword PathFindingState::findNextTileByModuloAmongPreviousSearchNotOnDefensiveStructure(int modulo, int x, int y)
        {
            int firstTile;
            // Match-driven: two identical arms (merged after allocation) make firstTile a colouring candidate, not a
            // scratch temporary, so the next load takes eax as in the original
            if (DAT_TribesState.ALG_ResultTileIndex > 4) {
                firstTile = this->searchQueue.tilesQueue[0];
            } else {
                firstTile = this->searchQueue.tilesQueue[0];
            }
            int const startGeneration = DAT_TileMapState.WalkLayer[firstTile];
            for (int _index = DAT_TribesState.ALG_ResultTileIndex;;) {
                int const _tile = this->searchQueue.tilesQueue[_index];
                int const _y = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[_tile];
                int const _distance = DAT_TileMapState.CertainPathLayer[_tile];
                if ((DAT_TileMapState.LogicLayer[_tile]
                        & (LogicHelpers::L_WALL_OR_GATEHOUSE | LogicHelpers::L_KEEP_NON_MANOR_HOUSE))
                        == 0
                    && _distance > 0) {
                    if ((abs(_tile - DAT_ViewportRenderState.translationMatrix[_y].addXgetTile - x) + abs(_y - y))
                                % modulo
                            == 0
                        && _distance < 4000) {
                        int const foundTile = this->searchQueue.tilesQueue[_index];
                        DAT_TribesState.ALG_ResultY = this->searchQueue.yQueue[_index];
                        DAT_TribesState.ALG_ResultTileIndex = _index;
                        DAT_TribesState.ALG_ResultX = foundTile
                            - DAT_ViewportRenderState.translationMatrix[DAT_TribesState.ALG_ResultY].addXgetTile;
                        return foundTile;
                    }
                }
                ++_index;
                if (_index > 4000 || DAT_TileMapState.WalkLayer[_tile] != startGeneration) {
                    return 0;
                }
            }
        }

    }
}
}
