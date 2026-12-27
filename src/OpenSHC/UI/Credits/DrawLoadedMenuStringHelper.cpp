#include "../Credits.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_ArrayOfStoredMenuStrings.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DAA00
    // FUNCTION: STRONGHOLDCRUSADER 0x004DA670
    void Credits::DrawLoadedMenuStringHelper(
        int loadedMenuStringIndex, int xPos, int yPos, int maxWidth, uint color, int fontSize, BOOLEnum isSingleLine)
    {
        xPos += DAT_WindowAndDirectDraw.mainMenuBorderWidth;
        yPos += DAT_WindowAndDirectDraw.mainMenuBorderHeight;
        if (!isSingleLine) {
            DAT_TextManagerObject.renderMultilineText(
                DAT_ArrayOfStoredMenuStrings[loadedMenuStringIndex], xPos, yPos, maxWidth, color, fontSize, 0);
        } else {
            DAT_TextManagerObject.renderTextToScreen(DAT_ArrayOfStoredMenuStrings[loadedMenuStringIndex], xPos, yPos,
                OpenSHC::Text::TTA_CENTER, color, fontSize, FALSE, 0);
        }
    }

}
}
