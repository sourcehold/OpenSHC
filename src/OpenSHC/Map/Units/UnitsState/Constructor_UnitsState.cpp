#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::Units::UnitsState;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053BCD0
        // FUNCTION: STRONGHOLDCRUSADER 0x0053B8B0
        UnitsState::UnitsState()
        {
            this->creationTime = timeGetTime();
            this->clearAllUnits();
            this->lastSelectedUnitID = 0;
            this->blockedMoveCounter = 0;
            this->lostChimps = 0;
            this->maxUnitCount = OPENSHC_MAX_UNITS;
        }

    }

}
}
