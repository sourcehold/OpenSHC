#include "../MenuViews.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/COL_WHITE.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F4400
    // FUNCTION: STRONGHOLDCRUSADER 0x004F4070
    void MenuViews::RenderNoViewsFoundWarning()
    {
        DAT_PencilRenderCore.drawPixelPattern4x4OverWholeScreen();
        int const top = (DAT_WindowAndDirectDraw.resolutionY - 40) / 2;
        int const left = (DAT_WindowAndDirectDraw.resolutionX - 400) / 2;
        DAT_PencilRenderCore.drawColorBox(left, top, left + 400, top + 40, COL_WHITE.shortValue);
        DAT_TextManagerObject.renderTextToScreen(s_No_views_have_been_found__005ab8c8,
            (DAT_WindowAndDirectDraw.resolutionX - 400) / 2, (DAT_WindowAndDirectDraw.resolutionY - 40) / 2 + 8, 400, 0,
            17, FALSE, 0);
    }

}
}
