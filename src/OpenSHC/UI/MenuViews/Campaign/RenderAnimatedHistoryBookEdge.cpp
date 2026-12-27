#include "../Campaign.func.hpp"

#include "OpenSHC/Globals/DAT_MissionDefinedData.hpp"
#include "OpenSHC/Globals/FLOAT_00ed312c.hpp"
#include "OpenSHC/Globals/FLOAT_Between1And5.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DB820
        // FUNCTION: STRONGHOLDCRUSADER 0x004DB490
        void Campaign::RenderAnimatedHistoryBookEdge()
        {
            FLOAT_00ed312c += FLOAT_Between1And5 / 6.0;
            if (FLOAT_00ed312c >= 50.0) {
                FLOAT_00ed312c = 0.0;
            }
            int const frame = (int)FLOAT_00ed312c;
            OpenSHC::UI::MenuViews::Campaign::RenderLoadedGfxInMenuArea(
                DAT_MissionDefinedData.HistoryBookEdgeSpriteIDs[frame] + 1, 672, 15);
        }

    }
}
}
