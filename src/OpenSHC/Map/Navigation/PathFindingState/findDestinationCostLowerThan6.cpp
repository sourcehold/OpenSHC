#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x0049C5C0
        BOOLEnum PathFindingState::findDestinationCostLowerThan6(int tile, int maxDistance)
        {
            uint _cost;
            this->searchQueue.readIndex = 0;
            if (this->searchQueue.writeIndex != 0) {
                byte* _pCost = DAT_TileMapState::instance.SEC_PathfindingCostTileMap1105[tile];
                while (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
                    int _y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                    int _tile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                    int _x = _tile - DAT_ViewportRenderState::instance.translationMatrix[_y].addXgetTile;
                    if (DAT_TileMapState::instance.WalkLayer[_tile] == this->searchGeneration
                        && (_cost = _pCost[_tile], _cost != 0) && 40 <= _cost && _cost <= 45
                        && DAT_TileMapState::instance.CertainPathLayer[_tile] >= maxDistance) {
                        this->ALG_ResultX = _x;
                        this->ALG_ResultY = _y;
                        this->ALG_ResultTile = _tile;
                        return TRUE;
                    }
                    this->searchQueue.readIndex++;
                    if (this->searchQueue.readIndex >= MC_MAP_TILES_COUNT) {
                        this->searchQueue.readIndex = 0;
                    }
                }
            }
            return FALSE;
        }

    }
}
}
