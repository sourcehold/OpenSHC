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

        // FUNCTION: STRONGHOLDCRUSADER 0x0045EF90
        void TextEditor::MenuItemRenderFunction_TextEditor_Scrollbar(
            int param_1, int thumbYPos, int param_3, int thumbHeight, BOOLEnum isDragged)
        {
            int const height = DAT_ButtonH::instance;
            int const y = DAT_ButtonY::instance;
            int const x = DAT_ButtonX::instance;
            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::PencilRenderCore_Func::drawScrollbar, DAT_PencilRenderCore::ptr)(
                DAT_ButtonX::instance, DAT_ButtonY::instance, DAT_ButtonH::instance, thumbYPos, isDragged, thumbHeight,
                0);
            // frame around the 20 pixel wide bar and its arrow buttons above and below it
            int const above = y - 1;
            int const right = x + 20;
            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::PencilRenderCore_Func::drawLine, DAT_PencilRenderCore::ptr)(
                x, above, right - 1, above, COL_VERY_SOFT_YELLOW::instance.shortValue);
            int const top = y - 22;
            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::PencilRenderCore_Func::drawLine, DAT_PencilRenderCore::ptr)(
                x, top, right - 1, top, COL_VERY_SOFT_YELLOW::instance.shortValue);
            int const bottom = y + height;
            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::PencilRenderCore_Func::drawLine, DAT_PencilRenderCore::ptr)(
                x, bottom, right - 1, bottom, COL_VERY_SOFT_YELLOW::instance.shortValue);
            int const lower = bottom + 21;
            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::PencilRenderCore_Func::drawLine, DAT_PencilRenderCore::ptr)(
                x, lower, right - 1, lower, COL_VERY_SOFT_YELLOW::instance.shortValue);
            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::PencilRenderCore_Func::drawLine, DAT_PencilRenderCore::ptr)(
                x - 1, top, x - 1, lower, COL_VERY_SOFT_YELLOW::instance.shortValue);
            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::PencilRenderCore_Func::drawLine, DAT_PencilRenderCore::ptr)(
                right, top, right, lower, COL_VERY_SOFT_YELLOW::instance.shortValue);
        }

    } // namespace MenuItems
} // namespace UI
} // namespace OpenSHC
