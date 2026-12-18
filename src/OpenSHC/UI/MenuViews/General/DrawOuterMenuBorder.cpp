#include "../General.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"

#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADER 0x00424BE0
        void General::DrawOuterMenuBorder()
        {
            if (DAT_WindowAndDirectDraw::instance.resolutionX <= 1024
                && DAT_WindowAndDirectDraw::instance.resolutionY <= 768) {
                return;
            }
            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::drawGfxOnFlaggedSurface,
                DAT_TextureRenderCoreObject::ptr)(DAT_TextureRenderCoreObject::instance.totalLoadedGfx - 1,
                (DAT_WindowAndDirectDraw::instance.resolutionX
                    - DAT_TextureRenderCoreObject::instance
                        .loadedGfxArray[DAT_TextureRenderCoreObject::instance.totalLoadedGfx - 1]
                        .width)
                    / 2,
                (DAT_WindowAndDirectDraw::instance.resolutionY
                    - DAT_TextureRenderCoreObject::instance
                        .loadedGfxArray[DAT_TextureRenderCoreObject::instance.totalLoadedGfx - 1]
                        .height)
                    / 2);
        }

    }
}
}
