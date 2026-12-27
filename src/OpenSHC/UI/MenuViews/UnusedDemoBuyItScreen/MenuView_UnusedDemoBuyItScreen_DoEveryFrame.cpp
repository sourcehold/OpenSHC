#include "../UnusedDemoBuyItScreen.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"

#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/INT_00b960e0.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace UnusedDemoBuyItScreen {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00426750
            // FUNCTION: STRONGHOLDCRUSADER 0x004266A0
            void MenuView_UnusedDemoBuyItScreen_DoEveryFrame()
            {
                DAT_TextureRenderCoreObject.drawGfxOnFlaggedSurface(0,
                    (DAT_WindowAndDirectDraw.resolutionX - DAT_TextureRenderCoreObject.loadedGfxArray[0].width) / 2
                        + INT_00b960e0,
                    (DAT_WindowAndDirectDraw.resolutionY - DAT_TextureRenderCoreObject.loadedGfxArray[0].height) / 2);
            }

        }
    }
}
}
