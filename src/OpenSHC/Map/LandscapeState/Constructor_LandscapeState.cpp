#include "../LandscapeState.func.hpp"

#include "OpenSHC/Map/LandscapeState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LandscapeState;

    // FUNCTION: STRONGHOLDCRUSADER 0x004F3930
    LandscapeState::LandscapeState()
    {
        this->creationTime = timeGetTime();
        this->clearRocksAndTrees();
        this->resetWind();
        this->isTreeGrowthEnabled = 1;
    }

    // The original folds this empty body with every other empty function into Global::DoNothing (0x00469F10).
    // FUNCTION: STRONGHOLDCRUSADER 0x00469F10 FOLDED
    LandscapeState::~LandscapeState() {}

}
}
