#include "../UnusedExtremeAd.func.hpp"

#include "OpenSHC/Globals/DAT_ARRAY_00ec0348.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DC4D0
        // FUNCTION: STRONGHOLDCRUSADER 0x004DC140
        int UnusedExtremeAd::FindCampaignMapHotspotAtMouse()
        {
            int const mouseY = DAT_MouseState.screenSpaceY;
            int const mouseX = DAT_MouseState.screenSpaceX;
            for (int i = 0; i < 24; ++i) {
                // Only image (1) and hover image (3) elements can be hit.
                if (DAT_ARRAY_00ec0348[i].type != 3 && DAT_ARRAY_00ec0348[i].type != 1) {
                    continue;
                }
                int const menuX = mouseX - DAT_WindowAndDirectDraw.mainMenuBorderWidth;
                if (menuX < DAT_ARRAY_00ec0348[i].x || menuX >= DAT_ARRAY_00ec0348[i].width + DAT_ARRAY_00ec0348[i].x) {
                    continue;
                }
                int const menuY = mouseY - DAT_WindowAndDirectDraw.mainMenuBorderHeight;
                if (menuY >= DAT_ARRAY_00ec0348[i].y
                    && menuY < DAT_ARRAY_00ec0348[i].height + DAT_ARRAY_00ec0348[i].y) {
                    return DAT_ARRAY_00ec0348[i].xSpace;
                }
            }
            return -1;
        }

    }
}
}
