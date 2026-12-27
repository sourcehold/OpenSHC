#include "../TextureRenderCore.func.hpp"

#include "OpenSHC/IO/ResourceManager.func.hpp"

#include "OpenSHC/Globals/DAT_ResourceManager.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00454930
        // FUNCTION: STRONGHOLDCRUSADER 0x00454700
        int TextureRenderCore::loadGFX8(char* gfx8Filename)
        {
            DAT_ResourceManager.resolveResourceFileName(OpenSHC::IO::FRT_GFX8, gfx8Filename);
            int const size = DAT_ResourceManager.getCurrentResourceSize();
            int const offset = this->loadedGfxArray[this->totalLoadedGfx].offsetInBuffer;
            // Only if it still fits into the buffer's 18250000 bytes
            if (offset + size > 18250000) {
                return -1;
            }
            byte* const destination = this->gmAndGfxImageDataBuffer + offset;
            if (!DAT_ResourceManager.readCurrentResourceIntoDestination(destination, size)) {
                return -1;
            }
            this->loadedGfxArray[this->totalLoadedGfx + 1].offsetInBuffer
                = this->loadedGfxArray[this->totalLoadedGfx].offsetInBuffer
                + DAT_ResourceManager.loadPositionInCurrentResource;
            // The file starts with the image's width and height
            this->loadedGfxArray[this->totalLoadedGfx].width = ((int*)destination)[0];
            this->loadedGfxArray[this->totalLoadedGfx].height = ((int*)destination)[1];
            ++this->totalLoadedGfx;
            return this->totalLoadedGfx - 1;
        }

    }
}
}
