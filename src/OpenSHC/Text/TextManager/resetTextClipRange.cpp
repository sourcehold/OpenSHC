#include "../TextManager.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046A160
    // FUNCTION: STRONGHOLDCRUSADER 0x00469F40
    void TextManager::resetTextClipRange()
    {
        this->textClipMin = 0;
        this->textClipMax = 10000;
    }

}
}
