#include "../MinimapViewState.func.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADER 0x004B5100
    MinimapViewState::MinimapViewState()
    {
        this->pendingRefreshPasses = 0;
        this->blinkFrame = 0;
    }

    // The original folds this empty body with every other empty function into Global::DoNothing (0x00469F10).
    // FUNCTION: STRONGHOLDCRUSADER 0x00469F10 FOLDED
    MinimapViewState::~MinimapViewState() {}

}
}
