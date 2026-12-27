#include "../ViewportRenderState.func.hpp"

namespace OpenSHC {
namespace Rendering {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00401040
    // FUNCTION: STRONGHOLDCRUSADER 0x00401040
    HEADER_INLINE int ViewportRenderState::translateXYToTile(int x, int y)
    {
        return this->translationMatrix[y].addXgetTile + x;
    }

}
}
