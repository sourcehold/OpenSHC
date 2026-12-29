#include "../TextManager.func.hpp"

#include "OpenSHC/Text/FontSizeClass.func.hpp"

namespace OpenSHC {
namespace Text {

#ifdef UNICODE
    // The language versions measure a character through its multibyte form
    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00472880
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00472880
    int TextManager::getCharWidth(TCHAR character, int fontSize)
    {
        TCHAR wideCharacter[1] = {character};
        char multiByte[4];
        WideCharToMultiByte(CP_ACP, 0, wideCharacter, 1, multiByte, sizeof(multiByte), NULL, NULL);
        return this->fontSizeClassArray[fontSize].getMultiByteCharWidth(multiByte[0]);
    }
#else
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046A940
    // FUNCTION: STRONGHOLDCRUSADER 0x0046A720
    int TextManager::getCharWidth(TCHAR character, int fontSize)
    {
        return this->fontSizeClassArray[fontSize].getCharAdvanceWidth(character);
    }
#endif

}
}
