#include "../WideCharMultiByteState.func.hpp"

namespace OpenSHC {
namespace Util {

    // FUNCTION: STRONGHOLDCRUSADER 0x0046B1B0
    WCHAR WideCharMultiByteState::singleMultiByteToWideChar(char character)
    {
        WCHAR buffer[10];
        this->multiByteToWideCharWithSize(buffer, &character, 1);
        return buffer[0];
    }

}
}
