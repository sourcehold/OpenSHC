#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        // FUNCTION: STRONGHOLDCRUSADER 0x004A65E0
        void PathFindingState::setDestinationPairsBasedOnPreviousSearch(int playerIDMin1, int attackedPlayerID)
        {
            int _pair = 0;
            this->searchQueue.readIndex = 0;
            if (this->searchQueue.writeIndex != 0) {
                do {
                    uint y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                    int _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                    uint x = _tile - DAT_ViewportRenderState::instance.translationMatrix[y].addXgetTile;
                    uint _attackedDistance
                        = DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[attackedPlayerID][_tile];
                    int _distance = DAT_TileMapState::instance.CertainPathLayer[_tile];
                    if (DAT_TileMapState::instance.WalkLayer[_tile] == this->searchGeneration && _attackedDistance != 0
                        && _attackedDistance >= 72 && _attackedDistance <= 75 && _distance <= 75 && _distance != 100) {
                        MACRO_CALL_MEMBER(
                            OpenSHC::Map::Navigation::PathFindingState_Func::budgetFloodFillOnCertainPathLayer, this)(
                            x, y, 100, 50);
                        DAT_GameState::instance.mapAndTime.unitMoveDestinationXYPairs[playerIDMin1][_pair].x = x;
                        DAT_GameState::instance.mapAndTime.unitMoveDestinationXYPairs[playerIDMin1][_pair].y = y;
                        _pair++;
                    }
                    if (_pair >= countof(DAT_GameState::instance.mapAndTime.unitMoveDestinationXYPairs[0])) {
                        return;
                    }
                    this->searchQueue.readIndex++;
                    if (this->searchQueue.readIndex >= MC_MAP_TILES_COUNT) {
                        this->searchQueue.readIndex = 0;
                    }
                } while (this->searchQueue.readIndex != this->searchQueue.writeIndex);
            }
        }

    }
}
}
