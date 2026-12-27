#include "../MapPropertiesState.func.hpp"

#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B8170
    // FUNCTION: STRONGHOLDCRUSADER 0x004B8000
    int MapPropertiesState::sumUnitCounts()
    {
        int sum = 0;
        for (int i = 0; i < 25; ++i) {
            sum += DAT_MapPropertiesState.scenarioEvents[DAT_MapPropertiesState.currentEventID]
                       .data.invasion.unitCountsPerUnitType[i];
        }
        this->DAT_InvasionEventItemUnitCountSum = sum;
        return sum;
    }

}
}
