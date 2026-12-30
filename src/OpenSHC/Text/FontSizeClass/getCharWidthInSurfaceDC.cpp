#include "../FontSizeClass.func.hpp"

namespace OpenSHC {
namespace Text {

#ifdef OPENSHC_CJK
    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x0046A130
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x0046A130
    int FontSizeClass::getCharWidthInSurfaceDC(WCHAR wideChar)
    {
        SelectObject(this->dc, this->hgdiobj);
        SIZE size;
        GetTextExtentPoint32(this->dc, &wideChar, 1, &size);
        return size.cx;
    }
#endif

}
}
