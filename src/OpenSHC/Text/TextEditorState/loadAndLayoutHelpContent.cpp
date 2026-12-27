#include "../TextEditorState.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00461BD0
    // FUNCTION: STRONGHOLDCRUSADER 0x004619D0
    void TextEditorState::loadAndLayoutHelpContent()
    {
        this->graphicFileCount = 0;
        this->soundFileCount = 0;
        this->topVisibleLineIndex = -1;
        this->helpContentScrollOffsetY = 0;
        if (!this->isCustomTextMode) {
            this->parseHlp();
            this->loadHelpSectionGraphics();
        }
        this->activeHelpHotspotIndex = 0;
        this->initializeAndLayoutHelpText();
    }

}
}
