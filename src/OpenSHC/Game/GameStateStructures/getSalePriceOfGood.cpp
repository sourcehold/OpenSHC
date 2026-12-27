#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Game/GameStateStructuresConstants.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00458B20
    // FUNCTION: STRONGHOLDCRUSADER 0x004588F0
    int GameStateStructures::getSalePriceOfGood(ResourceType resourceType)
    {
        return this->mapAndTime.buyAndSalesPriceArray[resourceType].salesPrice / TRDL_GOODS_PER_PRICE;
    }

}
}
