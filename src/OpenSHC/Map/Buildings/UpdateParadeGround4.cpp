#include "../Buildings.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004185B0
    // FUNCTION: STRONGHOLDCRUSADER 0x00418500
    void Buildings::UpdateParadeGround4()
    {
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 1;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIncrement = 1;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = 33;
    }

}
}
