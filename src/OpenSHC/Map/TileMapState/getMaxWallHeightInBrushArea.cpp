#include "../TileMapState.func.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_CRENEL;
    using OpenSHC::Map::LogicHelpers::L_STOCKPILE;
    using OpenSHC::Map::LogicHelpers::L_WALL_OR_GATEHOUSE;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00502CD0
    // FUNCTION: STRONGHOLDCRUSADER 0x00502950
    int TileMapState::getMaxWallHeightInBrushArea(int tile, int y)
    {
        int baseTile = tile;
        int baseY = y;
        int maxWallHeight = 0;
        for (int index = 1; index < 5; index++) {
            this->getTileForBrush(TRUE, index, &tile, &y, baseTile, baseY);
            if ((this->LogicLayer[tile] & L_WALL_OR_GATEHOUSE) == 0) {
                continue;
            }
            if ((this->LogicLayer[tile] & L_STOCKPILE) != 0) {
                continue;
            }
            if ((this->LogicLayer[tile] & L_CRENEL) != 0) {
                continue;
            }
            if (this->HeightLayer[tile] > maxWallHeight) {
                maxWallHeight = this->HeightLayer[tile];
            }
        }
        return maxWallHeight;
    }

}
}
