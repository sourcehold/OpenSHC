#include "../FontSizeClass.func.hpp"

namespace OpenSHC {
namespace Text {

#ifdef UNICODE
    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00469EF0
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00469EF0
    void FontSizeClass::createFont(LPCSTR faceName, int height, int weight, int yOffset)
    {
        this->hgdiobj = CreateFontA(height, 0, 0, 0, weight, FALSE, FALSE, FALSE, OPENSHC_FONT_CHARSET,
            OUT_RASTER_PRECIS, CLIP_DEFAULT_PRECIS, PROOF_QUALITY, DEFAULT_PITCH, faceName);
        this->yOffset = yOffset;
    }
#endif

}
}
