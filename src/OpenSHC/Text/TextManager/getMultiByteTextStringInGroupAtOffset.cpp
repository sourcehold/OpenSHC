#include "../TextManager.func.hpp"

#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"

#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"

namespace OpenSHC {
namespace Text {

#ifdef UNICODE
    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00472810
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00472810
    char* TextManager::getMultiByteTextStringInGroupAtOffset(eTextSections offsetIndex, int numInGroup)
    {
        static char multiByteText[3000];
        TCHAR* text = this->textStart + this->textOffsets[offsetIndex];
        while (numInGroup > 0) {
            --numInGroup;
            for (; *text != '\0'; ++text) {}
            for (; *text == '\0'; ++text) {}
        }
        DAT_WideCharMultiByteState.wideCharToMultiByteComplete(multiByteText, text);
        return multiByteText;
    }
#endif

}
}
