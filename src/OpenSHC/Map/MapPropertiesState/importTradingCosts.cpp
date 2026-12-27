#include "../MapPropertiesState.func.hpp"

#include "OpenSHC/Map/MapPropertiesStateConstants.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData2.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B7970
    // FUNCTION: STRONGHOLDCRUSADER 0x004B7800
    void MapPropertiesState::importTradingCosts()
    {
        DAT_GameState.mapAndTime.field1363_0x71c = 0;
        DAT_GameState.mapAndTime.field1364_0x720 = 0;
        DAT_GameState.mapAndTime.traderStayDuration = TRDT_STAY_DURATION;
        DAT_GameState.mapAndTime.traderSpawnInterval = TRDT_SPAWN_INTERVAL;
        DAT_GameState.mapAndTime.traderState = 0;
        DAT_GameState.mapAndTime.traderTimer = 0;
        for (int resourceType = 0; resourceType < countof(DAT_GameState.mapAndTime.isResourceTradeable);
            ++resourceType) {
            DAT_GameState.mapAndTime.copyOfBuyAndSalesPrice[resourceType].buyPrice
                = DAT_GameState.mapAndTime.buyAndSalesPriceArray[resourceType].buyPrice
                = DAT_RenderingDefinedData2.BuyPricePerResource[resourceType];
            DAT_GameState.mapAndTime.copyOfBuyAndSalesPrice[resourceType].salesPrice
                = DAT_GameState.mapAndTime.buyAndSalesPriceArray[resourceType].salesPrice
                = DAT_RenderingDefinedData2.SalesPricePerResource[resourceType];
            DAT_GameState.mapAndTime.unknownResouceFlagArray1[resourceType] = 0;
            DAT_GameState.mapAndTime.unknownResourceFlagArray2[resourceType] = 0;
            DAT_GameState.mapAndTime.isResourceTradeable[resourceType]
                = this->SEC_Section1065.tradeabilityArray[resourceType];
        }
    }

}
}
