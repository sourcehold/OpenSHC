#include "../TextManager.func.hpp"

#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"

#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"

namespace OpenSHC {
namespace Text {

#ifdef UNICODE
    // GLOBAL: STRONGHOLDCRUSADER_JAPANESE 0x00DF62E0
    // GLOBAL: STRONGHOLDCRUSADER_CHINESE 0x00DF62E0
    // the multibyte copy that getMultiByteTextStringInGroupAtOffset returns (a global of its own, not a function's
    // static, so that the layout's data-order.txt places it among the globals, where the original has it)
    __declspec(selectany) char DAT_MultiByteTextStringInGroup[3000];

    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00472810
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00472810
    char* TextManager::getMultiByteTextStringInGroupAtOffset(eTextSections offsetIndex, int numInGroup)
    {
        TCHAR* text = this->textStart + this->textOffsets[offsetIndex];
        while (numInGroup > 0) {
            --numInGroup;
            for (; *text != '\0'; ++text) {}
            for (; *text == '\0'; ++text) {}
        }
        DAT_WideCharMultiByteState.wideCharToMultiByteComplete(DAT_MultiByteTextStringInGroup, text);
        return DAT_MultiByteTextStringInGroup;
    }
#endif

}
}
