#include "../TextEditorState.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADER 0x00461550
    void TextEditorState::renderHelpDialogIfOpen()
    {
        if (this->isDialogStateInitialized) {
            this->drawHelpWindowBackground();
            this->setTextRenderingLogic();
        }
    }

}
}
