#include "../Drawing.func.hpp"

#include "OpenSHC/Rendering/ColorMode.hpp"

#include "OpenSHC/Globals/COL_BLACK.hpp"
#include "OpenSHC/Globals/COL_BLUE.hpp"
#include "OpenSHC/Globals/COL_BRIGHT_YELLOW.hpp"
#include "OpenSHC/Globals/COL_DARK_CYAN_GREY.hpp"
#include "OpenSHC/Globals/COL_DARK_GRAYISH_GREEN.hpp"
#include "OpenSHC/Globals/COL_DARK_GREEN.hpp"
#include "OpenSHC/Globals/COL_DARK_LIME.hpp"
#include "OpenSHC/Globals/COL_DARK_RED.hpp"
#include "OpenSHC/Globals/COL_GREYISH_YELLOW.hpp"
#include "OpenSHC/Globals/COL_LIGHT_GREY.hpp"
#include "OpenSHC/Globals/COL_LIME.hpp"
#include "OpenSHC/Globals/COL_MAGENTA.hpp"
#include "OpenSHC/Globals/COL_MODERATE_GREEN.hpp"
#include "OpenSHC/Globals/COL_RED.hpp"
#include "OpenSHC/Globals/COL_VERY_DARK_GREY.hpp"
#include "OpenSHC/Globals/COL_VERY_SOFT_YELLOW.hpp"
#include "OpenSHC/Globals/COL_VIVID_BLUE.hpp"
#include "OpenSHC/Globals/COL_WHITE.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00467AC0
    // FUNCTION: STRONGHOLDCRUSADER 0x00467890
    void Drawing::InitializeColors()
    {
        COL_BLUE.shortValue = 31;
        COL_BLACK.shortValue = 0;
        if (DAT_WindowAndDirectDraw.colorBitMode == OpenSHC::Rendering::RGB_555) {
            COL_RED.shortValue = (short)64512;
            COL_LIME.shortValue = 992;
            COL_DARK_GREEN.shortValue = 480;
            COL_WHITE.shortValue = 32767;
            COL_BRIGHT_YELLOW.shortValue = 29447;
            COL_MODERATE_GREEN.shortValue = 13063;
            COL_DARK_CYAN_GREY.shortValue = 13807;
            COL_VERY_DARK_GREY.shortValue = 7399;
            COL_MAGENTA.shortValue = 31775;
            COL_VIVID_BLUE.shortValue = 4703;
            COL_VERY_SOFT_YELLOW.shortValue = 30647;
        } else {
            COL_RED.shortValue = (short)63488;
            COL_LIME.shortValue = 1984;
            COL_DARK_GREEN.shortValue = 960;
            COL_WHITE.shortValue = (short)65535;
            COL_BRIGHT_YELLOW.shortValue = (short)50695;
            COL_MODERATE_GREEN.shortValue = 17927;
            COL_DARK_CYAN_GREY.shortValue = 31695;
            COL_VERY_DARK_GREY.shortValue = 14791;
            COL_MAGENTA.shortValue = (short)63519;
            COL_VIVID_BLUE.shortValue = 9407;
            COL_VERY_SOFT_YELLOW.shortValue = (short)61303;
        }
        COL_LIGHT_GREY.shortValue = (short)UI::Drawing::TransformToCurrentModeColor(192, 192, 192);
        COL_GREYISH_YELLOW.shortValue = (short)UI::Drawing::TransformToCurrentModeColor(215, 210, 164);
        COL_DARK_LIME.shortValue = (short)UI::Drawing::TransformToCurrentModeColor(41, 117, 32);
        COL_DARK_GRAYISH_GREEN.shortValue = (short)UI::Drawing::TransformToCurrentModeColor(104, 116, 88);
        COL_DARK_RED.shortValue = (short)UI::Drawing::TransformToCurrentModeColor(140, 0, 0);
    }

}
}
