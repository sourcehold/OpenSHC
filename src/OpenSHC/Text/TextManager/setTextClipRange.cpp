#include "../TextManager.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046A140
    // FUNCTION: STRONGHOLDCRUSADER 0x00469F20
    void TextManager::setTextClipRange(dword clipMin, dword clipMax)
    {
        this->textClipMin = clipMin;
        this->textClipMax = clipMax;
    }

}
}
