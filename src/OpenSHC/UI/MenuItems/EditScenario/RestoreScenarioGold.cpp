#include "../EditScenario.func.hpp"

#include "OpenSHC/Globals/DAT_CopyOfScenarioGold.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004B8380
        // FUNCTION: STRONGHOLDCRUSADER 0x004B8210
        void EditScenario::RestoreScenarioGold()
        {
            DAT_GameState.mapAndTime.scenarioGold = (short)DAT_CopyOfScenarioGold;
        }

    }
}
}
