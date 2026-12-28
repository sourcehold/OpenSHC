#include "../General.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"

#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {
        namespace General {

            // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042F170
            // FUNCTION: STRONGHOLDCRUSADER 0x004271E0
            void MenuView_General_DoEveryFrame_FirstGfxCentered()
            {
                DAT_TextureRenderCoreObject.drawGfxOnFlaggedSurface(0,
                    (DAT_WindowAndDirectDraw.resolutionX - DAT_TextureRenderCoreObject.loadedGfxArray[0].width) / 2,
                    (DAT_WindowAndDirectDraw.resolutionY - DAT_TextureRenderCoreObject.loadedGfxArray[0].height) / 2);
            }

        }
    }
}
}
