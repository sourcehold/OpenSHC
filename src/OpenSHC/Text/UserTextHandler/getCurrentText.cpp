#include "../UserTextHandler.func.hpp"

namespace OpenSHC {
namespace Text {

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
