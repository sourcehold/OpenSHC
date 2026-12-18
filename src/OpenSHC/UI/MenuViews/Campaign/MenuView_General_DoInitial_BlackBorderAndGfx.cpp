#include "../Campaign.func.hpp"

#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADER 0x004DB5C0
        void Campaign::MenuView_General_DoInitial_BlackBorderAndGfx()
        {
            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::PencilRenderCore_Func::drawColorBox, DAT_PencilRenderCore::ptr)(0,
                0, DAT_WindowAndDirectDraw::instance.resolutionX, DAT_WindowAndDirectDraw::instance.resolutionY,
                COL_BLACK::instance.shortValue);
            MACRO_CALL(OpenSHC::UI::MenuViews::General_Func::DrawOuterMenuBorder)();
            MACRO_CALL(OpenSHC::UI::MenuViews::Campaign_Func::RenderGfxHelperUnk)(0, 0, 0);
        }

    }
}
}
