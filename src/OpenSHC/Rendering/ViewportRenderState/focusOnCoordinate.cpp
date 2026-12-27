#include "../ViewportRenderState.func.hpp"

namespace OpenSHC {
namespace Rendering {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004E9030
    // FUNCTION: STRONGHOLDCRUSADER 0x004E8CA0
    void ViewportRenderState::focusOnCoordinate(int x, int y)
    {
        this->focusOnTile(this->translationMatrix[y].addXgetTile + x);
    }

}
}
