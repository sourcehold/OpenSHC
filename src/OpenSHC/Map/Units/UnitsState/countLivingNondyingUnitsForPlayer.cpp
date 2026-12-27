#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/UnitLogicState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00530610
        // FUNCTION: STRONGHOLDCRUSADER 0x005301F0
        int UnitsState::countLivingNondyingUnitsForPlayer(int unitType)
        {
            // the original counts units of one type; the name says "for player" but the parameter is a unit type
            int _count = 0;
            for (int unitID = 1; unitID < this->maxUnitCount; ++unitID) {
                if (this->units[unitID].logicalState == OpenSHC::Map::Units::ULS_NORMAL && !this->units[unitID].dying
                    && this->units[unitID].unitType == unitType) {
                    ++_count;
                }
            }
            return _count;
        }

    }
}
}
