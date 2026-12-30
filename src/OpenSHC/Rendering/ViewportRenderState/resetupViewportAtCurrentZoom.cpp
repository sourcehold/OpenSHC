#include "../ViewportRenderState.func.hpp"

namespace OpenSHC {
namespace Rendering {

    // FUNCTION: STRONGHOLDCRUSADER 0x004E7800
    void ViewportRenderState::resetupViewportAtCurrentZoom() { this->resetupViewport(this->viewportState.isZoomedOut); }

}
}
