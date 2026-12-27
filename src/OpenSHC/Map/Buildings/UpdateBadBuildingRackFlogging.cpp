#include "../Buildings.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00419330
    // FUNCTION: STRONGHOLDCRUSADER 0x00419340
    void Buildings::UpdateBadBuildingRackFlogging()
    {
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 0;
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
    }

}
}
