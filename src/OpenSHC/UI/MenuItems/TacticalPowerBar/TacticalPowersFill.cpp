#include "../TacticalPowerBar.func.hpp"

#include "OpenSHC/Globals/DAT_MissionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TacticalPowersHelpTextDisplayBool.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADER 0x004D9D90
        void TacticalPowerBar::TacticalPowersFill()
        {
            if (DAT_TacticalPowersHelpTextDisplayBool::instance != 0) {
                DAT_MissionDefinedData::instance.field39_0x1370 -= 1;
                if (DAT_MissionDefinedData::instance.field39_0x1370 == 0) {
                    DAT_TacticalPowersHelpTextDisplayBool::instance = 0;
                }
            }
        }

    }
}
}
