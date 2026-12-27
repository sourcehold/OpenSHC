#include "../BitMapState.func.hpp"

#include "OpenSHC/Globals/COL_MAGENTA.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046C8A0
    // FUNCTION: STRONGHOLDCRUSADER 0x0046C680
    void BitMapState::blitBitmap24BitToSurface565(int addExtra)
    {
        for (int y = this->high - 1; y >= 0; y -= this->step) {
            int writtenPixelCount = 0;
            for (int x = 0; x < this->total; x += this->step2) {

                unsigned short blue = ((unsigned char*)(this->address + this->stride24bit * y + x * 3))[0] >> 3;

                unsigned short green = ((unsigned char*)(this->address + this->stride24bit * y + x * 3))[1];
                if (this->mbr_0x18 == 0 && DAT_WindowAndDirectDraw.colorBitMode == Rendering::RGB_565) {
                    green >>= 2;
                } else {
                    green >>= 3;
                }
                green <<= 5;

                unsigned short red = ((unsigned char*)(this->address + this->stride24bit * y + x * 3))[2] >> 3;
                if (this->mbr_0x18 == 0 && DAT_WindowAndDirectDraw.colorBitMode == Rendering::RGB_565) {
                    red <<= 11;
                } else {
                    red <<= 10;
                }

                unsigned short pixel565 = red + green + blue;
                if (DAT_WindowAndDirectDraw.colorBitMode != Rendering::RGB_565 || this->mbr_0x18 != 0) {
                    pixel565 |= 0x8000;
                    // magenta with the alpha bit set, the colour key
                    if (pixel565 == 0xfc1f) {
                        pixel565 = COL_MAGENTA.shortValue;
                    }
                }
                *this->surface = pixel565;
                ++this->surface;
                ++writtenPixelCount;
            }
            if (addExtra != 0) {
                this->surface += (this->mbr_0x47c - writtenPixelCount);
            }
        }
        this->mbr_0x18 = 0;
    }

}
}
