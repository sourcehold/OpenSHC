#include "../ViewportRenderState.func.hpp"

namespace OpenSHC {
namespace Rendering {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004E9020
    // FUNCTION: STRONGHOLDCRUSADER 0x004E8C90
    void ViewportRenderState::restoreFocusTile() { this->focusOnTile(this->savedFocusTile); }

}
}
