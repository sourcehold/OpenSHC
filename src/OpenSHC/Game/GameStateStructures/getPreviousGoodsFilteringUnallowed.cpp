#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Game/Resources/ResourceType.hpp"

#include "OpenSHC/Globals/DAT_TroopDefinedData.hpp"

namespace OpenSHC {
namespace Game {

    using Resources::ResourceType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00458A50
    // FUNCTION: STRONGHOLDCRUSADER 0x00458820
    int GameStateStructures::getPreviousGoodsFilteringUnallowed(ResourceType resourceType)
    {
        if (resourceType == Resources::RT_PITCH) {
            resourceType = Resources::RT_PARTIALPITCH;
        }
        // index is the search result, so it outlives the loop and cannot be scoped to a for-init
        int index = 0;
        for (; DAT_TroopDefinedData.MarketResourceCycleArray[index] != resourceType; ++index) {}
        --index;
        if (index < 0) {
            index = 19;
        }
        // not a for-loop: the step is an advance plus a wrap, which does not fit a for-increment
        while (this->mapAndTime.isResourceTradeable[DAT_TroopDefinedData.MarketResourceCycleArray[index]] == 0) {
            --index;
            if (index < 0) {
                index = 19;
            }
        }
        return DAT_TroopDefinedData.MarketResourceCycleArray[index];
    }

}
}
