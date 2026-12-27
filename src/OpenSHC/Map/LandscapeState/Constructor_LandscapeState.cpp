#include "../LandscapeState.func.hpp"

#include "OpenSHC/Map/LandscapeState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LandscapeState;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F3CC0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F3930
    LandscapeState::LandscapeState()
    {
        this->creationTime = timeGetTime();
        this->clearRocksAndTrees();
        this->resetWind();
        this->isTreeGrowthEnabled = 1;
    }

}
}
