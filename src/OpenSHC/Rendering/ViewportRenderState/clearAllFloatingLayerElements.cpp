#include "../ViewportRenderState.func.hpp"

#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Rendering {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004E66D0
    // FUNCTION: STRONGHOLDCRUSADER 0x004E6340
    void ViewportRenderState::clearAllFloatingLayerElements()
    {
        for (int floaterIndex = 1; floaterIndex < this->availableFloaterIndex; floaterIndex++) {
            DAT_TileMapState.FloatingLayer[this->floatersArray[floaterIndex].tile] = 0;
            this->floatersArray[floaterIndex].nextFloaterID = 0;
        }
        this->availableFloaterIndex = 1;
    }

}
}
