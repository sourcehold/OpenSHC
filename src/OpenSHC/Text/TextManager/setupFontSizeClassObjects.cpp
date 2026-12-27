#include "../TextManager.func.hpp"

#include "OpenSHC/Text/FontSizeClass.func.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Text/FontRenderType.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046A0A0
    // FUNCTION: STRONGHOLDCRUSADER 0x00469E70
    void TextManager::setupFontSizeClassObjects()
    {
        this->fontSizeClassArray[15].setupFontSizeClassObject(
            IO::Graphics::GID_FONT_STRONGHOLD_AA, this->imagesPerFontSet * 0, FRT_BLENDED_COLOR, 32, 46, 1, 5);
        this->fontSizeClassArray[16].setupFontSizeClassObject(
            IO::Graphics::GID_FONT_STRONGHOLD_AA, this->imagesPerFontSet * 1, FRT_BLENDED_COLOR, 22, 32, 1, 5);
        this->fontSizeClassArray[17].setupFontSizeClassObject(
            IO::Graphics::GID_FONT_STRONGHOLD_AA, this->imagesPerFontSet * 2, FRT_BLENDED_COLOR, 18, 27, 1, 4);
        this->fontSizeClassArray[18].setupFontSizeClassObject(
            IO::Graphics::GID_FONT_STRONGHOLD_AA, this->imagesPerFontSet * 3, FRT_BLENDED_COLOR, 13, 20, 1, 3);
        this->fontSizeClassArray[19].setupFontSizeClassObject(
            IO::Graphics::GID_FONT_STRONGHOLD_AA, this->imagesPerFontSet * 4, FRT_BLENDED_COLOR, 10, 16, 1, 3);
    }

}
}
