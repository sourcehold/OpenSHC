#include "../GameCore.func.hpp"

#include "OpenSHC/Globals/DAT_ScrollingHandler.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046BD40
    // FUNCTION: STRONGHOLDCRUSADER 0x0046BB20
    void GameCore::updateMenuRedrawCountdown()
    {
        if (this->countdown > 0) {
            --this->countdown;
        }
        if (DAT_ViewportRenderState.viewportState.isMouseInViewport == 0 && !DAT_ScrollingHandler.isScrolling_0x0) {
            this->countdown = 1;
            this->forty = 0;
        }
    }

}
}
