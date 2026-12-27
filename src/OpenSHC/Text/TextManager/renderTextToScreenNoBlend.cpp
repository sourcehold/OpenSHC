#include "../TextManager.func.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00424370
    // FUNCTION: STRONGHOLDCRUSADER 0x00424360
    void TextManager::renderTextToScreenNoBlend(char const* textAddress, int xParam, int yParam,
        TextAlignment alignment, BGR24 color, int fontSize, BOOLEnum keepOffsetX)
    {
        this->renderTextToScreen(textAddress, xParam, yParam, alignment, color, fontSize, keepOffsetX, 0);
    }

}
}
