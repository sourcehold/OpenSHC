#include "../MinimapViewState.func.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B5270
    // FUNCTION: STRONGHOLDCRUSADER 0x004B5100
    MinimapViewState::MinimapViewState()
    {
        this->pendingRefreshPasses = 0;
        this->blinkFrame = 0;
    }

}
}
