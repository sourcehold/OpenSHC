#include "../TextManager.func.hpp"

namespace OpenSHC {
namespace Text {

#ifdef UNICODE
    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00474910
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00474910
    void TextManager::renderInGameTextWithShadow(char const* textAddress, int xParam, int yParam,
        TextAlignment alignment, uint foregroundColor, uint backgroundColor, int fontSize, BOOLEnum keepOffsetX,
        int blendStrength)
    {
        int const savedXOffset = this->currentXOffset;
        int const savedField24 = this->firstCharIconEnabled;
        this->drawingTextShadow = TRUE;
        this->renderTextToScreen(
            textAddress, xParam, yParam, alignment, backgroundColor, fontSize, keepOffsetX, blendStrength);
        this->currentXOffset = savedXOffset;
        this->firstCharIconSpacingEnabled = savedField24;
        this->renderTextToScreen(
            textAddress, xParam - 2, yParam - 1, alignment, foregroundColor, fontSize, keepOffsetX, blendStrength);
        this->drawingTextShadow = FALSE;
    }
#endif

}
}
