#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"

#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADER 0x004DA640
    void Drawing::RenderMenuGfxHelper(int gfxIndex, int x, int y, int blendStrength)
    {
        MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGfxTgxWithBlending,
            DAT_TextureRenderCoreObject::ptr)(gfxIndex, DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + x,
            DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + y, blendStrength);
    }

}
}
