#include "../TacticalPowerBar.func.hpp"

#include "OpenSHC/Globals/DAT_MissionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TacticalPowersHelpTextDisplayBool.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DA120
        // FUNCTION: STRONGHOLDCRUSADER 0x004D9D90
        void TacticalPowerBar::TacticalPowersFill()
        {
            if (DAT_TacticalPowersHelpTextDisplayBool != 0) {
                DAT_MissionDefinedData.tacticalPowersHelpTextCountdown -= 1;
                if (DAT_MissionDefinedData.tacticalPowersHelpTextCountdown == 0) {
                    DAT_TacticalPowersHelpTextDisplayBool = 0;
                }
            }
        }

    }
}
}
