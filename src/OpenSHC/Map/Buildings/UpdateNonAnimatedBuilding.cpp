#include "../Buildings.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x004180E0
    void Buildings::UpdateNonAnimatedBuilding()
    {
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 0;
    }

}
}
