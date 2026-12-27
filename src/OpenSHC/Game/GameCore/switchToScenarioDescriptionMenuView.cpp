#include "../GameCore.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00471C00
    // FUNCTION: STRONGHOLDCRUSADER 0x004719E0
    void GameCore::switchToScenarioDescriptionMenuView()
    {
        this->removeJesterAndLadyUnitsInCertainMissions();
        DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_SCENARIO_DESCRIPTION, 0);
        DAT_GameCore.gameSuspended = 0;
    }

}
}
