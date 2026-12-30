#include "../ViewportRenderState.func.hpp"

namespace OpenSHC {
namespace Rendering {

    // FUNCTION: STRONGHOLDCRUSADER 0x004E8C50
    void ViewportRenderState::saveFocusTileAndCenterPreview()
    {
        this->updateBuildingPreviewPosition(
            this->screenPixelWidth / 2 + this->windowX, this->screenPixelHeight / 2 + this->windowY);
        this->savedFocusTile = this->viewportState.mouseFlatTile;
    }

}
}
