#include "../TextureRenderCore.func.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00455B10
        // FUNCTION: STRONGHOLDCRUSADER 0x004558E0
        void TextureRenderCore::drawGfxOnFlaggedSurface(int gfxIndex, int xPos, int yPos)
        {
            // The pixels follow the 8-byte header (width and height)
            this->drawTgxOnFlaggedSurface(xPos, yPos, this->loadedGfxArray[gfxIndex].width,
                this->loadedGfxArray[gfxIndex].height,
                (ushort*)(this->gmAndGfxImageDataBuffer + this->loadedGfxArray[gfxIndex].offsetInBuffer + 8));
        }

    }
}
}
