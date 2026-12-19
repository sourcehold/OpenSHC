#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Game/GameStateStructuresConstants.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADER 0x004588A0
    int GameStateStructures::getBuyPrice(undefined4 playerID, int resourceType, int amount)
    {
        return (this->mapAndTime.buyAndSalesPriceArray[resourceType].buyPrice / TRDL_GOODS_PER_PRICE) * amount;
    }

}
}
