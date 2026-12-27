#include "../PathFindingState.func.hpp"

#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Navigation {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0049C730
        // FUNCTION: STRONGHOLDCRUSADER 0x0049C5C0
        BOOLEnum PathFindingState::findSearchedTileInCastleDistance40To45(int tile, int maxDistance)
        {
            this->searchQueue.readIndex = 0;
            while (this->searchQueue.readIndex != this->searchQueue.writeIndex) {
                int const y = this->searchQueue.yQueue[this->searchQueue.readIndex];
                int const queuedTile = this->searchQueue.tilesQueue[this->searchQueue.readIndex];
                // read before the tests: the compiler then forms the cost row once in front of the loop
                uint const cost = DAT_TileMapState.SEC_PathfindingCostTileMap1105[tile][queuedTile];
                int const x = queuedTile - DAT_ViewportRenderState.translationMatrix[y].addXgetTile;
                if (DAT_TileMapState.WalkLayer[queuedTile] == this->searchGeneration && cost != 0 && 40 <= cost
                    && cost <= 45 && DAT_TileMapState.CertainPathLayer[queuedTile] >= maxDistance) {
                    this->ALG_ResultX = x;
                    this->ALG_ResultY = y;
                    this->ALG_ResultTile = queuedTile;
                    return TRUE;
                }
                this->searchQueue.readIndex++;
                if (this->searchQueue.readIndex >= MC_MAP_TILES_COUNT) {
                    this->searchQueue.readIndex = 0;
                }
            }
            return FALSE;
        }

    }
}
}
