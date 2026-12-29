#include "../LowLevelMemory.func.hpp"

#ifdef UNICODE
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"

#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"
#endif

namespace OpenSHC {
namespace IO {

#ifdef UNICODE
    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00472AA0
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00472AA0
    void LowLevelMemory::putFileNameAndAppendFileExtension(WCHAR* sourceName, WCHAR* dest, char* extension)
    {
        WCHAR wideExtension[20];
        DAT_WideCharMultiByteState.multiByteToWideCharacter(wideExtension, extension);
        int length = 0;
        for (; sourceName[length] != L'\0' && sourceName[length] != L'.'; ++length) {
            dest[length] = sourceName[length];
        }
        dest[length++] = L'.';
        dest[length] = L'\0';
        wcscat(dest, wideExtension);
    }
#endif

}
}
