#include "../Credits.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"

#include "OpenSHC/Globals/DAT_00eb9b28.hpp"
#include "OpenSHC/Globals/DAT_00eb9b2c.hpp"
#include "OpenSHC/Globals/DAT_00eb9b30.hpp"
#include "OpenSHC/Globals/DAT_00eb9b34.hpp"
#include "OpenSHC/Globals/DAT_00eb9b38.hpp"
#include "OpenSHC/Globals/DAT_00eb9b3c.hpp"
#include "OpenSHC/Globals/DAT_00eb9b40.hpp"
#include "OpenSHC/Globals/DAT_ArrayOfStoredMenuStrings.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/FLOAT_00eb9b1c.hpp"
#include "OpenSHC/Globals/FLOAT_Between1And5.hpp"
#include "OpenSHC/Globals/INT_00eb9b20.hpp"
#include "OpenSHC/Globals/INT_00eb9b24.hpp"

namespace OpenSHC {
namespace UI {
    namespace Credits {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DB720
        // FUNCTION: STRONGHOLDCRUSADER 0x004DB390
        void RenderScrollingCreditsTextFrame(float frameTime)
        {
            FLOAT_00eb9b1c -= FLOAT_Between1And5 * frameTime;
            if (FLOAT_00eb9b1c <= 0.0f) {
                FLOAT_00eb9b1c += 100.0;
                INT_00eb9b20 += 1;
                if (INT_00eb9b20 > INT_00eb9b24) {
                    DAT_00eb9b28 = 1;
                }
            }
            if (DAT_00eb9b28 != 0) {
                DAT_TextManagerObject.renderMultilineText(DAT_ArrayOfStoredMenuStrings[DAT_00eb9b2c],
                    DAT_00eb9b30 + DAT_WindowAndDirectDraw.mainMenuBorderWidth,
                    DAT_00eb9b34 + DAT_WindowAndDirectDraw.mainMenuBorderHeight, DAT_00eb9b38, DAT_00eb9b3c,
                    DAT_00eb9b40, 0);
            } else {
                DAT_TextManagerObject.renderTypewriterText(INT_00eb9b20, (int)FLOAT_00eb9b1c,
                    DAT_00eb9b30 + DAT_WindowAndDirectDraw.mainMenuBorderWidth,
                    DAT_00eb9b34 + DAT_WindowAndDirectDraw.mainMenuBorderHeight, DAT_00eb9b3c, DAT_00eb9b40);
            }
        }

    }
}
}
