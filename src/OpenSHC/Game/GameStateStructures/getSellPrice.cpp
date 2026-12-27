#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Game/GameStateStructuresConstants.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00458B40
    // FUNCTION: STRONGHOLDCRUSADER 0x00458910
    int GameStateStructures::getSellPrice(int playerID, int resourceType, int amount)
    {
        return (this->mapAndTime.buyAndSalesPriceArray[resourceType].salesPrice / TRDL_GOODS_PER_PRICE) * amount;
    }

}
}
