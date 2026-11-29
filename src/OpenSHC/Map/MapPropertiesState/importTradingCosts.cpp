#include "../MapPropertiesState.func.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x004B7800
    void MapPropertiesState::importTradingCosts()
    {
        DAT_GameState::instance.mapAndTime.field1363_0x71c = 0;
        DAT_GameState::instance.mapAndTime.field1364_0x720 = 0;
        DAT_GameState::instance.mapAndTime.traderRelated1 = 10;
        DAT_GameState::instance.mapAndTime.traderRelatedCounter2 = 6;
        DAT_GameState::instance.mapAndTime.traderRelated2 = 0;
        DAT_GameState::instance.mapAndTime.traderRelatedCounter1 = 0;
        for (int resourceType = 0; resourceType < countof(DAT_GameState::instance.mapAndTime.isResourceTradeable);
            ++resourceType) {
            DAT_GameState::instance.mapAndTime.copyOfBuyAndSalesPrice[resourceType].buyPrice
                = DAT_GameState::instance.mapAndTime.buyAndSalesPriceArray[resourceType].buyPrice
                = DAT_RenderingDefinedData::instance.BuyPricePerResource[resourceType];
            DAT_GameState::instance.mapAndTime.copyOfBuyAndSalesPrice[resourceType].salesPrice
                = DAT_GameState::instance.mapAndTime.buyAndSalesPriceArray[resourceType].salesPrice
                = DAT_RenderingDefinedData::instance.SalesPricePerResource[resourceType];
            DAT_GameState::instance.mapAndTime.unknownResouceFlagArray1[resourceType] = 0;
            DAT_GameState::instance.mapAndTime.unknownResourceFlagArray2[resourceType] = 0;
            DAT_GameState::instance.mapAndTime.isResourceTradeable[resourceType]
                = this->SEC_Section1065.tradeabilityArray[resourceType];
        }
    }

}
}
