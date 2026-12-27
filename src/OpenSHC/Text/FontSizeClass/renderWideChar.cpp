#include "../FontSizeClass.func.hpp"

#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"

#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00473A60
    // FUNCTION: STRONGHOLDCRUSADER 0x00473830
    int FontSizeClass::renderWideChar(WCHAR wideChar, int xPos, int yPos, int bgr24, int blendStrengthUnk)
    {
        return this->renderChar(
            DAT_WideCharMultiByteState.singleWideCharToMultiByte(wideChar), xPos, yPos, bgr24, blendStrengthUnk);
    }

}
}
