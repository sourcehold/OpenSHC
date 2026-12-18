#include "../Campaign.func.hpp"

#include "OpenSHC/Globals/DAT_MissionDefinedData.hpp"
#include "OpenSHC/Globals/FLOAT_00ed312c.hpp"
#include "OpenSHC/Globals/FLOAT_Between1And5.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADER 0x004DB490
        void Campaign::RenderHistoryBookEdgeUnk()
        {
            FLOAT_00ed312c::instance += FLOAT_Between1And5::instance / 6.0;
            if (FLOAT_00ed312c::instance >= 50.0) {
                FLOAT_00ed312c::instance = 0.0;
            }
            int const frame = (int)FLOAT_00ed312c::instance;
            MACRO_CALL(OpenSHC::UI::MenuViews::Campaign_Func::RenderGfxHelperUnk)(
                DAT_MissionDefinedData::instance.HistoryBookEdgeSpriteIDs[frame] + 1, 672, 15);
        }

    }
}
}
