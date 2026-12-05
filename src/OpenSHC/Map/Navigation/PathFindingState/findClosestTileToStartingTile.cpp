#include "../PathFindingState.func.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADER 0x00496EC0
        int PathFindingState::findClosestTileToStartingTile(int param_1)
        {
            int const startTile = this->searchQueue.tilesQueue[0];
            int closestDistance = 4000;
            int closestIndex = 0;
            int const startGeneration = DAT_TileMapState::instance.WalkLayer[startTile];
            int const startDistance = DAT_TileMapState::instance.CertainPathLayer[startTile];
            // the first entry is always read: the step and the end test come at the bottom
            for (int _index = DAT_TribesState::instance.ALG_ResultTileIndex;;) {
                int const _tile = this->searchQueue.tilesQueue[_index];
                int const _distance = DAT_TileMapState::instance.CertainPathLayer[_tile];
                if (_distance > 0 && (_distance - startDistance) % param_1 == 0 && _distance < closestDistance) {
                    closestDistance = _distance;
                    closestIndex = _index;
                }
                ++_index;
                if (_index > 4000 || DAT_TileMapState::instance.WalkLayer[_tile] != startGeneration) {
                    break;
                }
            }
            int const closestTile = this->searchQueue.tilesQueue[closestIndex];
            DAT_TribesState::instance.ALG_ResultY = this->searchQueue.yQueue[closestIndex];
            DAT_TribesState::instance.ALG_ResultTileIndex = closestIndex;
            DAT_TribesState::instance.ALG_ResultX = closestTile
                - DAT_ViewportRenderState::instance.translationMatrix[DAT_TribesState::instance.ALG_ResultY]
                      .addXgetTile;
            return closestTile;
        }

    }
}
}
