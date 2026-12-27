#include "../ViewportRenderState.func.hpp"

namespace OpenSHC {
namespace Rendering {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004E7B90
    // FUNCTION: STRONGHOLDCRUSADER 0x004E7800
    void ViewportRenderState::resetupViewportAtCurrentZoom() { this->resetupViewport(this->viewportState.isZoomedOut); }

}
}
