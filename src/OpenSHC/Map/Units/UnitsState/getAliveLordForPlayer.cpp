#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00537C10
        // FUNCTION: STRONGHOLDCRUSADER 0x005377F0
        int UnitsState::getAliveLordForPlayer(int playerID)
        {
            for (int unitID = 1; unitID < this->maxUnitCount; ++unitID) {
                if (this->units[unitID].unitType == OpenSHC::Map::Units::UT_LORD
                    && this->units[unitID].owner == playerID
                    && this->units[unitID].logicalState == OpenSHC::Map::Units::ULS_NORMAL
                    && !this->units[unitID].dying) {
                    return unitID;
                }
            }
            return 0;
        }

    }
}
}
