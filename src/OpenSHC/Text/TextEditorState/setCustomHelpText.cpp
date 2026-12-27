#include "../TextEditorState.func.hpp"

#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"

#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004622F0
    // FUNCTION: STRONGHOLDCRUSADER 0x004620F0
    void TextEditorState::setCustomHelpText(char* helpText, int bufferSize)
    {
        this->customHelpTextPointer = helpText;
        this->isCustomHelpTextWide = 0;
        this->customHelpTextBufferSize = bufferSize;
        DAT_WideCharMultiByteState.multiByteToWideCharacter(this->helpTextBuffer, helpText);
        this->customHelpTextLength = strlen(helpText);
        this->isTextHelpDialogMode = TRUE;
        this->loadAndLayoutHelpContent();
    }

}
}
