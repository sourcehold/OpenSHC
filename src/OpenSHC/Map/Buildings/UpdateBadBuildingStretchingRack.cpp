#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00419280
    // FUNCTION: STRONGHOLDCRUSADER 0x00419290
    void Buildings::UpdateBadBuildingStretchingRack()
    {
        int owner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderColorPlayerID = 0;
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        int const buildingID = DAT_CurrentBuildingID;
        // indexing by the global rather than buildingID is required for 100% match
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 0;
        DAT_BuildingsState.buildings[buildingID].renderBlendStrength = 0;
        DAT_BuildingsState.updateBuildingSignpostCounter(buildingID, 1);
        short* renderPtr = &DAT_BuildingsState.buildings[buildingID].renderAnimation;
        *renderPtr = DAT_GameState.playerDataArray[owner].fearFactorLevel <= -3;
        DAT_BuildingsState.buildings[buildingID].animationFrame
            = (char)DAT_BuildingDefinedData
                  .BadBuildingStretchingRackAnimationFrames[DAT_BuildingsState.buildings[buildingID].animationIndex];
        if (DAT_BuildingsState.buildings[buildingID].animationFrame <= 0) {
            DAT_BuildingsState.buildings[buildingID].animationIndex = 0;
            DAT_BuildingsState.buildings[buildingID].animationFrame = 1;
        }
    }

}
}
