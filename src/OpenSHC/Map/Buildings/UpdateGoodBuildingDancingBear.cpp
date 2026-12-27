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

    // renderAnimation = (owner fearFactorLevel >= 3) (signed setge at 0x41973E). Frame table entry read with
    // movsx; <= 0 (jg at 0x41975E) restarts the animation at index 0, frame 1.
    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004196C0
    // FUNCTION: STRONGHOLDCRUSADER 0x004196D0
    void Buildings::UpdateGoodBuildingDancingBear()
    {
        int owner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        int buildingID = DAT_CurrentBuildingID;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 0;
        DAT_BuildingsState.buildings[buildingID].renderBlendStrength = 0;
        DAT_BuildingsState.updateBuildingSignpostCounter(buildingID, 1);
        OpenSHC::Map::Buildings::Building* bear = &DAT_BuildingsState.buildings[buildingID];
        bear->renderAnimation = DAT_GameState.playerDataArray[owner].fearFactorLevel >= 3;
        int frame
            = (char)DAT_BuildingDefinedData
                  .GoodBuildingDancingBearAnimationFrames[DAT_BuildingsState.buildings[buildingID].animationIndex];
        DAT_BuildingsState.buildings[buildingID].animationFrame = frame;
        if (frame <= 0) {
            DAT_BuildingsState.buildings[buildingID].animationIndex = 0;
            DAT_BuildingsState.buildings[buildingID].animationFrame = 1;
        }
    }

}
}
