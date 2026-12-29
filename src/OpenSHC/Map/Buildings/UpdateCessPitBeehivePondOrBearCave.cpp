#include "../Buildings.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x004196B0
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x004196B0
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00419770
    // FUNCTION: STRONGHOLDCRUSADER 0x00418F70
    void Buildings::UpdateCessPitBeehivePondOrBearCave()
    {
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 0;
    }

}
}
