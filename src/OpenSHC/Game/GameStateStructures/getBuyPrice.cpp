#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Game/GameStateStructuresConstants.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00458AD0
    // FUNCTION: STRONGHOLDCRUSADER 0x004588A0
    int GameStateStructures::getBuyPrice(undefined4 playerID, int resourceType, int amount)
    {
        return (this->mapAndTime.buyAndSalesPriceArray[resourceType].buyPrice / TRDL_GOODS_PER_PRICE) * amount;
    }

}
}
