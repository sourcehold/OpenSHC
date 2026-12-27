#include "../General.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"

#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00424BF0
        // FUNCTION: STRONGHOLDCRUSADER 0x00424BE0
        void General::DrawOuterMenuBorder()
        {
            if (DAT_WindowAndDirectDraw.resolutionX <= 1024 && DAT_WindowAndDirectDraw.resolutionY <= 768) {
                return;
            }
            DAT_TextureRenderCoreObject.drawGfxOnFlaggedSurface(DAT_TextureRenderCoreObject.totalLoadedGfx - 1,
                (DAT_WindowAndDirectDraw.resolutionX
                    - DAT_TextureRenderCoreObject.loadedGfxArray[DAT_TextureRenderCoreObject.totalLoadedGfx - 1].width)
                    / 2,
                (DAT_WindowAndDirectDraw.resolutionY
                    - DAT_TextureRenderCoreObject.loadedGfxArray[DAT_TextureRenderCoreObject.totalLoadedGfx - 1].height)
                    / 2);
        }

    }
}
}
