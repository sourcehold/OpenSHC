#include "../WildlifeState.func.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x0052DF10
    WildlifeState::WildlifeState()
    {
        this->clearWildlifeState();
        this->DAT_DebugDataMapDataDisplayType = 8;
    }

    // The original folds this empty body with every other empty function into Global::DoNothing (0x00469F10).
    // FUNCTION: STRONGHOLDCRUSADER 0x00469F10 FOLDED
    WildlifeState::~WildlifeState() {}

}
}
