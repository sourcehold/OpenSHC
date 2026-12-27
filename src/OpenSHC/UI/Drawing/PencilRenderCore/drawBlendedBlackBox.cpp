#include "../PencilRenderCore.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00471220
        // FUNCTION: STRONGHOLDCRUSADER 0x00471000
        void PencilRenderCore::drawBlendedBlackBox(int left, int top, int right, int bottom, int blendStrengh)
        {
            this->setupPencilSurface();
            BOOLEnum const _drawReady = this->setupPencil(left, top, right, bottom, 0);
            if (!_drawReady) {
                return;
            }
            DAT_TextureRenderCoreObject.renderBlendedBlackBox(
                this->drawStartX, this->drawStartY, this->drawEndX, this->drawEndY, blendStrengh);
        }

    }
}
}
