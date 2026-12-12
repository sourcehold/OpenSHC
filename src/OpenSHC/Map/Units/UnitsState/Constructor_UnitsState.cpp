#include "../UnitsState.func.hpp"

#include "OpenSHC/Map/Units/UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::Units::UnitsState;

        // FUNCTION: STRONGHOLDCRUSADER 0x0053B8B0
        UnitsState::UnitsState()
        {
            this->creationTime = timeGetTime();
            MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::clearAllUnits, this)();
            this->lastSelectedUnitID = 0;
            this->unknownInitially0_01 = 0;
            this->lostChimps = 0;
            this->maxUnitCount = 2500;
        }

        // The original folds this empty body with every other empty function into Global::DoNothing (0x00469F10).
        // FUNCTION: STRONGHOLDCRUSADER 0x00469F10 FOLDED
        UnitsState::~UnitsState() {}

    }

}
}
