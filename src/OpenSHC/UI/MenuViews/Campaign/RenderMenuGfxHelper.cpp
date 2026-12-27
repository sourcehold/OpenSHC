#include "../Campaign.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"

#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DA9D0
        // FUNCTION: STRONGHOLDCRUSADER 0x004DA640
        void Campaign::RenderMenuGfxHelper(int gfxIndex, int x, int y, int blendStrength)
        {
            DAT_TextureRenderCoreObject.renderGfxTgxWithBlending(gfxIndex,
                DAT_WindowAndDirectDraw.mainMenuBorderWidth + x, DAT_WindowAndDirectDraw.mainMenuBorderHeight + y,
                blendStrength);
        }

    }
}
}
