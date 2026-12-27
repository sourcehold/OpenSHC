#include "../WideCharMultiByteState.func.hpp"

namespace OpenSHC {
namespace Util {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046B390
    // FUNCTION: STRONGHOLDCRUSADER 0x0046B170
    char WideCharMultiByteState::singleWideCharToMultiByte(WCHAR wideChar)
    {
        char _byteBuffer[12];
        this->wideCharToMultiByteWithSize(_byteBuffer, &wideChar, 1);
        return _byteBuffer[0];
    }

}
}
