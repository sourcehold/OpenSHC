#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00525780
        // FUNCTION: STRONGHOLDCRUSADER 0x00525370
        void TribesState::standUpAllTribeUnits(int tribeID)
        {
            int unitSelectionIndex = 0;
            while (unitSelectionIndex < this->tribes[tribeID].size) {
                int const unitID = this->getUnitIDForIndexInTribe(tribeID, unitSelectionIndex);
                unitSelectionIndex++;
                if (DAT_UnitsState.units[unitID].logicalState == Map::Units::ULS_NORMAL
                    && !DAT_UnitsState.units[unitID].dying) {
                    DAT_UnitsState.standUpIfSeated(unitID);
                    DAT_UnitsState.units[unitID].animationCycleNumber = 0;
                    DAT_UnitsState.units[unitID].rabbitMovementSlowdown = 0;
                }
            }
        }

    }
}
}
