#include "../GameStateStructures.func.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00458AC0
    // FUNCTION: STRONGHOLDCRUSADER 0x00458890
    int GameStateStructures::getBatchBuyPrice(undefined4 playerID, int resourceType)
    {
        return this->mapAndTime.buyAndSalesPriceArray[resourceType].buyPrice;
    }

}
}
