#include "../TextEditorState.func.hpp"

namespace OpenSHC {
namespace Text {

#ifdef UNICODE
    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x004624D0
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x004624D0
    void TextEditorState::setCustomHelpText(WCHAR* helpText, int bufferSize)
    {
        this->customHelpTextPointer = (char*)helpText;
        this->isCustomHelpTextWide = 1;
        this->customHelpTextBufferSize = bufferSize;
        wcscpy(this->helpTextBuffer, helpText);
        this->customHelpTextLength = wcslen(helpText);
        this->isTextHelpDialogMode = TRUE;
        this->loadAndLayoutHelpContent();
    }
#endif

}
}
