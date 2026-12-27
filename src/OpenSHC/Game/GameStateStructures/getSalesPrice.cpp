#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Game/GameStateStructuresConstants.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045BA20
    // FUNCTION: STRONGHOLDCRUSADER 0x0045B7F0
    int GameStateStructures::getSalesPrice(int playerID, int resourceType)
    {
        return (this->mapAndTime.buyAndSalesPriceArray[resourceType].salesPrice / TRDL_GOODS_PER_PRICE)
            * this->getSellResourceAmount(playerID, resourceType);
    }

}
}
