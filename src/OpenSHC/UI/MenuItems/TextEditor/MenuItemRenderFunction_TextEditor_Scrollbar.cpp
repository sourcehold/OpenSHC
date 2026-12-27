#include "../TextEditor.func.hpp"

#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"

#include "OpenSHC/Globals/COL_VERY_SOFT_YELLOW.hpp"
#include "OpenSHC/Globals/DAT_ButtonH.hpp"
#include "OpenSHC/Globals/DAT_ButtonX.hpp"
#include "OpenSHC/Globals/DAT_ButtonY.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045F190
        // FUNCTION: STRONGHOLDCRUSADER 0x0045EF90
        void TextEditor::MenuItemRenderFunction_TextEditor_Scrollbar(
            int param_1, int thumbYPos, int param_3, int thumbHeight, BOOLEnum isDragged)
        {
            int const height = DAT_ButtonH;
            int const y = DAT_ButtonY;
            int const x = DAT_ButtonX;
            DAT_PencilRenderCore.drawScrollbar(
                DAT_ButtonX, DAT_ButtonY, DAT_ButtonH, thumbYPos, isDragged, thumbHeight, 0);
            int const above = y - 1;
            int const right = x + 20;
            DAT_PencilRenderCore.drawLine(x, above, right - 1, above, (ushort)(COL_VERY_SOFT_YELLOW.shortValue));
            int const top = y - 22;
            DAT_PencilRenderCore.drawLine(x, top, right - 1, top, (ushort)(COL_VERY_SOFT_YELLOW.shortValue));
            int const bottom = y + height;
            DAT_PencilRenderCore.drawLine(x, bottom, right - 1, bottom, (ushort)(COL_VERY_SOFT_YELLOW.shortValue));
            int const lower = bottom + 21;
            DAT_PencilRenderCore.drawLine(x, lower, right - 1, lower, (ushort)(COL_VERY_SOFT_YELLOW.shortValue));
            DAT_PencilRenderCore.drawLine(x - 1, top, x - 1, lower, (ushort)(COL_VERY_SOFT_YELLOW.shortValue));
            DAT_PencilRenderCore.drawLine(right, top, right, lower, (ushort)(COL_VERY_SOFT_YELLOW.shortValue));
        }

    }
}
}
