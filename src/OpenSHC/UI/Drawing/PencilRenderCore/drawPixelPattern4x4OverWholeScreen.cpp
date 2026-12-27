#include "../PencilRenderCore.func.hpp"

#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00471500
        // FUNCTION: STRONGHOLDCRUSADER 0x004712E0
        void PencilRenderCore::drawPixelPattern4x4OverWholeScreen()
        {
            this->setupPencilSurface();
            // The 4x4 pattern tiled over the whole screen
            for (this->currentY = 0; this->currentY < DAT_WindowAndDirectDraw.resolutionY; this->currentY += 4) {
                for (this->currentX = 0; this->currentX < DAT_WindowAndDirectDraw.resolutionX; this->currentX += 4) {
                    this->drawPixelPattern4x4(this->currentX, this->currentY);
                }
            }
        }

    }
}
}
