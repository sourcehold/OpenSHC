#include "../TextManager.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004246C0
    // FUNCTION: STRONGHOLDCRUSADER 0x004246B0
    int TextManager::computeTextWidthForTextGroup(eTextSections textOffsetIndex, int textNumInGroup, int fontSize)
    {
        return this->computeTextWidth(this->getTextStringInGroupAtOffset(textOffsetIndex, textNumInGroup), fontSize);
    }

}
}
