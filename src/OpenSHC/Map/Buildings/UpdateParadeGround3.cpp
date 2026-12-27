#include "../Buildings.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00418580
    // FUNCTION: STRONGHOLDCRUSADER 0x004184D0
    void Buildings::UpdateParadeGround3()
    {
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 1;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIncrement = 1;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = 31;
    }

}
}
