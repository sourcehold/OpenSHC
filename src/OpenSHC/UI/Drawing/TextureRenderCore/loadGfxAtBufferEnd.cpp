#include "../TextureRenderCore.func.hpp"

#include "OpenSHC/IO/ResourceManager.func.hpp"

#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004549F0
        // FUNCTION: STRONGHOLDCRUSADER 0x004547C0
        int TextureRenderCore::loadGfxAtBufferEnd(char* fileName)
        {
            // loads a gfx file (the menu edges, for example), packed backwards from the end of the buffer's 18250000
            // bytes
            DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_GFX, fileName);
            int const size = DAT_ResourceManager.getCurrentResourceSize();
            byte* const destination = this->gmAndGfxImageDataBuffer
                - this->loadedGfxArray[this->backwardsLoadedGfxIndex_0x16C850].backwardsOffsetInBuffer - size
                + 18250000;
            if (!DAT_ResourceManager.readCurrentResourceIntoDestination(destination, size)) {
                return -1;
            }
            // the picture's 8-byte header holds its width and height
            if (DAT_WindowAndDirectDraw.colorBitMode == OpenSHC::Rendering::RGB_565) {
                this->transformTgxFromRGB555ToRGB565(
                    (ushort*)(destination + 8), DAT_ResourceManager.loadPositionInCurrentResource - 8);
            }
            this->loadedGfxArray[this->backwardsLoadedGfxIndex_0x16C850].offsetInBuffer = 18250000
                - this->loadedGfxArray[this->backwardsLoadedGfxIndex_0x16C850].backwardsOffsetInBuffer - size;
            this->loadedGfxArray[this->backwardsLoadedGfxIndex_0x16C850 - 1].backwardsOffsetInBuffer
                = this->loadedGfxArray[this->backwardsLoadedGfxIndex_0x16C850].backwardsOffsetInBuffer
                + DAT_ResourceManager.loadPositionInCurrentResource;
            this->loadedGfxArray[this->backwardsLoadedGfxIndex_0x16C850].backwardsOffsetInBuffer
                = this->loadedGfxArray[this->backwardsLoadedGfxIndex_0x16C850 - 1].backwardsOffsetInBuffer;
            this->loadedGfxArray[this->backwardsLoadedGfxIndex_0x16C850].width = ((int*)destination)[0];
            this->loadedGfxArray[this->backwardsLoadedGfxIndex_0x16C850].height = ((int*)destination)[1];
            --this->backwardsLoadedGfxIndex_0x16C850;
            return this->backwardsLoadedGfxIndex_0x16C850 + 1;
        }

    }
}
}
