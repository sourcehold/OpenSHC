#include "../WideCharMultiByteState.func.hpp"

#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

namespace OpenSHC {
namespace Util {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046B2F0
    // FUNCTION: STRONGHOLDCRUSADER 0x0046B0D0
    int WideCharMultiByteState::multiByteToWideCharacter(LPWSTR lpWideCharStr, LPCSTR lpMultiByteStr)
    {
        int const numberOfBytes = strlen(lpMultiByteStr) + 1; // includes null terminator
        return MultiByteToWideChar(DAT_TextManagerObject.codePage, MB_PRECOMPOSED, lpMultiByteStr, numberOfBytes,
            lpWideCharStr, numberOfBytes);
    }

}
}
