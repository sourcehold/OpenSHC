#include "../TextEditorState.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045F280
    // FUNCTION: STRONGHOLDCRUSADER 0x0045F080
    int TextEditorState::helpToken_getHelpTokenAdvanceLength(HelpTextToken token)
    {
        switch (token) {
        case Enums::HTT_PIC:
            return 4;

        case Enums::HTT_FONT:
        case Enums::HTT_COLOUR:
        case Enums::HTT_LINK:
        case Enums::HTT_LINKCOLOUR:
        case Enums::HTT_SOUND:
        case Enums::HTT_STRING:
        case Enums::HTT_INCLUDE:
            return 3;

        default:
            return 1;
        }
    }

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045F2D0
    // FUNCTION: STRONGHOLDCRUSADER 0x0045F0D0
    void TextEditorState::helpToken_insertSpaceForHelpTextToken(HelpTextToken token)
    {
        int tokenLength = this->helpToken_getHelpTokenAdvanceLength(token);
        for (int textIndex = this->customHelpTextLength; textIndex >= this->activeHelpHotspotIndex; --textIndex) {
            this->helpTextBuffer[textIndex + tokenLength] = this->helpTextBuffer[textIndex];
        }
        this->customHelpTextLength += tokenLength;
    }

}
}
