#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Map/LandscapeState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LandscapeState;

    // FUNCTION: STRONGHOLDCRUSADER 0x004F3930
    LandscapeState::LandscapeState()
    {
        this->creationTime = timeGetTime();
        MACRO_CALL_MEMBER(OpenSHC::Map::LandscapeState_Func::clearRocksAndTrees, this)();
        MACRO_CALL_MEMBER(OpenSHC::Map::LandscapeState_Func::resetWind, this)();
        this->field_0x4 = 1;
    }

    // The original folds this empty body with every other empty function into Global::DoNothing (0x00469F10).
    // FUNCTION: STRONGHOLDCRUSADER 0x00469F10 FOLDED
    LandscapeState::~LandscapeState() {}

}
}
