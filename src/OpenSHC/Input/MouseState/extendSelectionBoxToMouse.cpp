#include "../MouseState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Input {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00470D50
    // FUNCTION: STRONGHOLDCRUSADER 0x00470B30
    void MouseState::extendSelectionBoxToMouse()
    {
        this->previousSelectionBox.right
            = this->screenSpaceX + DAT_ViewportRenderState.viewportState.currentCameraOffsetX;
        this->previousSelectionBox.bottom
            = this->screenSpaceY + DAT_ViewportRenderState.viewportState.currentCameraOffsetY;

        if (DAT_ViewportRenderState.viewportState.isZoomedOut) {
            this->selectionBox.right
                = (DAT_ViewportRenderState.viewportState.currentCameraOffsetX + this->screenSpaceX) * 2 + 2;
            this->selectionBox.bottom
                = (DAT_ViewportRenderState.viewportState.currentCameraOffsetY + this->screenSpaceY) * 2 + 2;
        } else {
            this->selectionBox.right = this->previousSelectionBox.right;
            this->selectionBox.bottom = this->previousSelectionBox.bottom;
        }

        DAT_MouseState.selectionBoxMode = 2;

        DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
            this->selectionBox.left, this->selectionBox.top, this->selectionBox.right, this->selectionBox.bottom);

        if (16 < DAT_DirectionAlgorithmState.distanceHigh) {
            DAT_MouseState.selectionBoxState = 1;
        }
    }

}
}
