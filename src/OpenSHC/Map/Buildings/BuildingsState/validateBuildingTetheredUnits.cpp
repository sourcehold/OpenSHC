#include "../BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Buildings {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00417480
        // FUNCTION: STRONGHOLDCRUSADER 0x004173D0
        void BuildingsState::validateBuildingTetheredUnits(int buildingID)
        {
            this->buildings[buildingID].garrisonTarget_OR_tetheredUnitCount = 0;
            for (int slot = 0; slot < 4; ++slot) {
                int const unitID = this->buildings[buildingID].insideUnitID[slot];
                if (unitID != 0) {
                    if (this->buildings[buildingID].insideUnitUID[slot] == DAT_UnitsState.units[unitID].uid) {
                        ++this->buildings[buildingID].garrisonTarget_OR_tetheredUnitCount;
                    } else {
                        this->buildings[buildingID].insideUnitID[slot] = 0;
                        this->buildings[buildingID].insideUnitUID[slot] = 0;
                    }
                }
            }
        }

    }
}
}
