#include "../BitMapState.func.hpp"

#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046CAF0
    // FUNCTION: STRONGHOLDCRUSADER 0x0046C8D0
    void BitMapState::copyBitmapToTextureBuffer()
    {
        unsigned char* dest = (unsigned char*)DAT_TextureRenderCoreObject.bitmapBuffer;
        for (int y = this->high - 1; y >= 0; --y) {
            for (int x = 0; x < this->total; ++x) {
                *dest = *(unsigned char*)(this->stride8bit * y + this->address + x);
                ++dest;
            }
        }
    }

}
}
