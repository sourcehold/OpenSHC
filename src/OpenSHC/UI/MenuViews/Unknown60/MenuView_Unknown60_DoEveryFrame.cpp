#include "../Unknown60.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/Unknown60.func.hpp"

#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/DAT_Unknown60CheckTime.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x004408D0
        // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x004408D0
        void Unknown60::MenuView_Unknown60_DoEveryFrame()
        {
            DAT_TextureRenderCoreObject.drawGfxOnFlaggedSurface(0,
                (DAT_WindowAndDirectDraw.resolutionX - DAT_TextureRenderCoreObject.loadedGfxArray[0].width) / 2,
                (DAT_WindowAndDirectDraw.resolutionY - DAT_TextureRenderCoreObject.loadedGfxArray[0].height) / 2);
            // every three seconds: whether the notice may go on
            int const now = timeGetTime();
            if (now - DAT_Unknown60CheckTime > 3000) {
                DAT_Unknown60CheckTime = now;
                OpenSHC::UI::MenuItems::Unknown60::MenuItemActionHandler_Unknown60_Buttons(8);
            }
        }

    }
}
}
