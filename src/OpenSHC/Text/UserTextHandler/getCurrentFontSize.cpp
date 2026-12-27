#include "../UserTextHandler.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00469A90
    // FUNCTION: STRONGHOLDCRUSADER 0x00469860
    int UserTextHandler::getCurrentFontSize() { return this->textArrayFontSizes[this->textArrayIndex]; }

}
}
