#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x00419650
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x00419650
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00419660
    // FUNCTION: STRONGHOLDCRUSADER 0x00419670
    void Buildings::UpdateGoodBuildingShrine()
    {
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].defensePointX
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingEntryX;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].defensePointY
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingEntryY;
    }

}
}
