#include "../Credits.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Rendering/Enums/RenderTargetInt.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/DAT_00ed2784.hpp"
#include "OpenSHC/Globals/DAT_ARRAY_00ed26d0.hpp"
#include "OpenSHC/Globals/DAT_ArrayOfStoredMenuStrings.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/INT_00eb0e28.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DB460
    // FUNCTION: STRONGHOLDCRUSADER 0x004DB0D0
    void Credits::DisplayFullScreenTextPage(int stringIndex)
    {
        OpenSHC::Rendering::Enums::RenderTargetInt const previousPencilTarget = DAT_PencilRenderCore.surfaceTarget;
        OpenSHC::Rendering::Enums::RenderTargetInt const previousTextTarget = DAT_TextManagerObject.textSurfaceTarget;
        DAT_TextManagerObject.textSurfaceTarget = OpenSHC::Rendering::Enums::RT_MAP_GAME;
        DAT_PencilRenderCore.surfaceTarget = OpenSHC::Rendering::Enums::RT_MAP_GAME;
        DAT_PencilRenderCore.drawColorBox(0, 0, 600, 800, COL_BLACK.shortValue);
        DAT_TextManagerObject.renderMultilineText(
            DAT_ArrayOfStoredMenuStrings[stringIndex], 15, 205, 525, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, 0);
        DAT_TextManagerObject.textSurfaceTarget = previousTextTarget;
        DAT_PencilRenderCore.surfaceTarget = previousPencilTarget;
        INT_00eb0e28 = DAT_TextManagerObject.lastMultilineTextHeight + 215;
        if (INT_00eb0e28 < 220) {
            INT_00eb0e28 = 220;
        }
        DAT_00ed2784 = 0;
        DAT_ARRAY_00ed26d0[0].x = timeGetTime();
    }

}
}
