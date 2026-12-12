#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::Map::LogicHelpers::L_KEEP_NON_MANOR_HOUSE;
        using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;

        /*
          WARNING: Enum "MappersEnum": Some values do not have unique names
         */
        /*
          decompilerscript: committed: 2025-01-30 21:57:43.216000
         */
        // FUNCTION: STRONGHOLDCRUSADER 0x00497080
        dword PathFindingState::pathFindingResultBased(int param_1, int ySpace, int y, int extraDistance)
        {
            // continue the search results where the last call stopped, while they belong to the same search
            int const _generation = DAT_TileMapState::instance.WalkLayer[this->searchQueue.tilesQueue[0]];
            int _index = DAT_TribesState::instance.ALG_ResultTileIndex;
            int* _pTile = &this->searchQueue.tilesQueue[_index];
            int _tile;
            do {
                _tile = *_pTile;
                int const _tileY = DAT_ViewportRenderState::instance.tileTranslationMatrix_YComponent[_tile];
                int const _distance = DAT_TileMapState::instance.CertainPathLayer[_tile];
                if ((DAT_TileMapState::instance.LogicLayer[_tile] & (L_WALL_OR_GATEHOUSE | L_KEEP_NON_MANOR_HOUSE)) != 0
                    && _distance > 0) {
                    if (_distance > extraDistance + 12) {
                        return 0;
                    }
                    int const _distanceX
                        = abs(_tile - DAT_ViewportRenderState::instance.translationMatrix[_tileY].addXgetTile - ySpace);
                    if ((_distanceX + abs(_tileY - y)) % param_1 == 0 && _distance < 4000) {
                        int const _result = this->searchQueue.tilesQueue[_index];
                        int const _resultY = this->searchQueue.yQueue[_index];
                        DAT_TribesState::instance.ALG_ResultY = _resultY;
                        DAT_TribesState::instance.ALG_ResultTileIndex = _index;
                        DAT_TribesState::instance.ALG_ResultX
                            = _result - DAT_ViewportRenderState::instance.translationMatrix[_resultY].addXgetTile;
                        return _result;
                    }
                }
                _index++;
                _pTile++;
                if (_index > 4000) {
                    return 0;
                }
            } while (DAT_TileMapState::instance.WalkLayer[_tile] == _generation);
            return 0;
        }

    }
}
}
