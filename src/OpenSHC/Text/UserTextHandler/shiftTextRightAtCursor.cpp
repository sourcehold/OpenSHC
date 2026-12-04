#include "../UserTextHandler.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADER 0x00469930
    void UserTextHandler::shiftTextRightAtCursor(int startIndex, int count)
    {
        this->textArray[this->textArrayIndex][count + startIndex + 1] = '\0';
        do {
            this->textArray[this->textArrayIndex][count + startIndex]
                = this->textArray[this->textArrayIndex][count + startIndex - 1];
            --count;
        } while (count > 0);
    }

}
}
