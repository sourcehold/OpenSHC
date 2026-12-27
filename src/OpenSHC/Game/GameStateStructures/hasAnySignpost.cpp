#include "../GameStateStructures.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00456C10
    // FUNCTION: STRONGHOLDCRUSADER 0x004569E0
    BOOLEnum GameStateStructures::hasAnySignpost()
    {
        int signpostCount = 0;
        for (int slot = 0; slot < 8; ++slot) {
            if (this->mapAndTime.signpostIDs[slot] > 0
                && DAT_BuildingsState.buildings[this->mapAndTime.signpostIDs[slot]].buildingType
                    == Map::Buildings::BT_SIGNPOST) {
                ++signpostCount;
            }
        }
        return signpostCount > 0;
    }

}
}
