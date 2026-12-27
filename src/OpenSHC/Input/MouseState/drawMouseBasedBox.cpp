#include "../MouseState.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/COL_WHITE.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"

namespace OpenSHC {
namespace Input {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00472CC0
    // FUNCTION: STRONGHOLDCRUSADER 0x00472A90
    void MouseState::drawMouseBasedBox()
    {
        if (!DAT_MouseState.selectionBoxState) {
            return;
        }
        if (!DAT_MouseState.leftClickState && !DAT_MouseState.draggingStopped) {
            this->resetMouseCursorState();
            return;
        }
        int const left = this->previousSelectionBox.left;
        int const right = this->previousSelectionBox.right;
        int const top = this->previousSelectionBox.top;
        int const bottom = this->previousSelectionBox.bottom;

        DAT_PencilRenderCore.surfaceTarget = Rendering::Enums::RT_MAP_GAME;
        DAT_PencilRenderCore.drawBorderBox(left, top, right, bottom, COL_BLACK.shortValue);

        DAT_PencilRenderCore.drawBorderBox(left + 1, top + 1, right - 1, bottom - 1, COL_WHITE.shortValue);

        DAT_PencilRenderCore.surfaceTarget = Rendering::Enums::RT_SCREEN_MENU;
    }

}
}
