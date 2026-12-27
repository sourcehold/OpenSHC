#include "../PathFindingState.func.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        /*
          WARNING: Enum "MappersEnum": Some values do not have unique names
         */
        /*
          decompilerscript: committed: 2025-01-30 21:57:43.216000
         */
        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00497100
        // FUNCTION: STRONGHOLDCRUSADER 0x00496F90
        int PathFindingState::findNextTileInExistingSearchThatIsModuloDistanceAway(int modulo, int x, int y)
        {
            // continue the search results where the last call stopped, while they belong to the same search;
            // without a hit the first queued tile is the result
            // Match-driven: two vanishing tests on the first queued tile in front of three identical arms make it a
            // register candidate, so the generation read below reuses eax as in the original.
            int const _firstTile = this->searchQueue.tilesQueue[0];
            int _result;
            if (_firstTile > 12345678) {
                _result = 0;
            } else if (_firstTile > 87654321) {
                _result = 0;
            } else {
                _result = 0;
            }
            // once more behind the arms: this store is the one that stays, and it sits behind the block in which the
            // registers are saved (the original stores the 0 after `push edi`)
            _result = 0;
            int const _generation = DAT_TileMapState.WalkLayer[_firstTile];
            int _index = DAT_TribesState.ALG_ResultTileIndex;
            int* _pTile = &this->searchQueue.tilesQueue[_index];
            int _tile;
            do {
                _tile = *_pTile;
                int const _distance = DAT_TileMapState.CertainPathLayer[_tile];
                int const _tileY = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[_tile];
                if (_distance > 0
                    && (abs(_tile - DAT_ViewportRenderState.translationMatrix[_tileY].addXgetTile - x)
                           + abs(_tileY - y))
                            % modulo
                        == 0
                    && _distance < 4000) {
                    // Match-driven: three identical arms, merged away later with both tests. At register colouring
                    // they are extra uses of the index (four arms), which is then served before the distance (ebx /
                    // ebp).
                    if (DAT_TribesState.ALG_ResultX == 12345) {
                        _result = _index;
                    } else if (DAT_TribesState.ALG_ResultY == 23456) {
                        _result = _index;
                    } else if (DAT_TribesState.ALG_ResultTileIndex == 34567) {
                        _result = _index;
                    } else {
                        _result = _index;
                    }
                    break;
                }
                _index++;
                _pTile++;
                if (_index > 4000) {
                    break;
                }
            } while (DAT_TileMapState.WalkLayer[_tile] == _generation);
            int const _resultTile = this->searchQueue.tilesQueue[_result];
            DAT_TribesState.ALG_ResultY = this->searchQueue.yQueue[_result];
            DAT_TribesState.ALG_ResultX
                = _resultTile - DAT_ViewportRenderState.translationMatrix[DAT_TribesState.ALG_ResultY].addXgetTile;
            DAT_TribesState.ALG_ResultTileIndex = _result;
            return _resultTile;
        }

    }
}
}
