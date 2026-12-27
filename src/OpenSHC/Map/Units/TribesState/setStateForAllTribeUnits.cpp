#include "../TribesState.func.hpp"

#include "OpenSHC/Map/Units/States/UnitStateShort.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"

#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Map::Units::States::UnitStateShort;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00525710
        // FUNCTION: STRONGHOLDCRUSADER 0x00525300
        void TribesState::setStateForAllTribeUnits(int tribeID, UnitStateShort unitState)
        {
            int unitSelectionIndex = 0;
            while (unitSelectionIndex < this->tribes[tribeID].size) {
                int const unitID = this->getUnitIDForIndexInTribe(tribeID, unitSelectionIndex);
                unitSelectionIndex++;
                if (DAT_UnitsState.units[unitID].logicalState == Map::Units::ULS_NORMAL
                    && !DAT_UnitsState.units[unitID].dying) {
                    DAT_UnitsState.units[unitID].state.generic = unitState;
                    DAT_UnitsState.units[unitID].animationCycleNumber = 0;
                    DAT_UnitsState.units[unitID].seated = 0;
                }
            }
        }

    }
}
}
