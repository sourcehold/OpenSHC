#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Game/GameStateStructuresConstants.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00458B70
    // FUNCTION: STRONGHOLDCRUSADER 0x00458940
    int GameStateStructures::getSellResourceAmount(int playerID, int resourceType)
    {
        int const stock = this->playerDataArray[playerID].currentResources[resourceType];
        if (stock < SBS_SELL_ALL_BELOW) {
            return stock;
        }
        if (stock < SBS_SMALL_STOCK_LIMIT) {
            return SBS_SMALL_STOCK_AMOUNT;
        }
        if (stock < SBS_MEDIUM_STOCK_LIMIT) {
            return SBS_MEDIUM_STOCK_AMOUNT;
        }
        if (stock < SBS_LARGE_STOCK_LIMIT) {
            return SBS_LARGE_STOCK_AMOUNT;
        }
        return SBS_HUGE_STOCK_AMOUNT;
    }

}
}
