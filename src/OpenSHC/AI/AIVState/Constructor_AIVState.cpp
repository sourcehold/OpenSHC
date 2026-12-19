#include "../AIVState.func.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADER 0x004F13E0
    AIVState::AIVState() { this->wipeAIVsAndHeatMaps(); }

    // The original folds this empty body with every other empty function into Global::DoNothing (0x00469F10).
    // FUNCTION: STRONGHOLDCRUSADER 0x00469F10 FOLDED
    AIVState::~AIVState() {}

}
}
