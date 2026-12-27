#include "../MinimapViewState.func.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B5470
    // FUNCTION: STRONGHOLDCRUSADER 0x004B5300
    void MinimapViewState::triggerMinimapRedraw(int unknown)
    {
        if (this->pendingRefreshPasses == 0) {
            this->refreshProgressPercent = 0;
            this->pendingRefreshPasses = 2;
            return;
        }
        this->pendingRefreshPasses = 1;
    }

}
}
