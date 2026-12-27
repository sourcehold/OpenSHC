#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Game/GameStateStructuresConstants.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00458B00
    // FUNCTION: STRONGHOLDCRUSADER 0x004588D0
    int GameStateStructures::getBuyPriceForOneUnit(int resourceType)
    {
        return this->mapAndTime.buyAndSalesPriceArray[resourceType].buyPrice / TRDL_GOODS_PER_PRICE;
    }

}
}
