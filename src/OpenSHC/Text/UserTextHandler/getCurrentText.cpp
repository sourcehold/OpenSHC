#include "../UserTextHandler.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004699F0
    // FUNCTION: STRONGHOLDCRUSADER 0x004697C0
    TCHAR* UserTextHandler::getCurrentText()
    {
        if (this->isTextEntryActive == 0) {
            return NULL;
        }
        return this->textArray[this->textArrayIndex];
    }

}
}
