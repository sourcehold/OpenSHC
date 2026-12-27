#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/UI/Enums/BuildingsAndStatusMenuTabType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004185E0
    // FUNCTION: STRONGHOLDCRUSADER 0x00418530
    void Buildings::UpdateBadBuildingGallows()
    {
        int const owner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        int const buildingID = DAT_CurrentBuildingID;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 0;
        DAT_BuildingsState.updateBuildingSignpostCounter(DAT_CurrentBuildingID, 1);
        int const fear = DAT_GameState.playerDataArray[owner].fearFactorLevel;
        if (fear <= -3) {
            DAT_BuildingsState.buildings[buildingID].renderAnimation = 1;
            DAT_BuildingsState.buildings[buildingID].buildingIsVisuallyActive = 0;
        } else {
            DAT_BuildingsState.buildings[buildingID].renderAnimation = 0;
            if (fear <= -1) {
                DAT_BuildingsState.buildings[buildingID].buildingIsVisuallyActive = 1;
            } else {
                DAT_BuildingsState.buildings[buildingID].buildingIsVisuallyActive = 0;
            }
        }
        DAT_BuildingsState.buildings[buildingID].spriteOffetX = -35;
        // assignment via a local stack pointer is required for 100% match
        short* spriteOffetYPtr = &DAT_BuildingsState.buildings[buildingID].spriteOffetY;
        *spriteOffetYPtr = -109;
        DAT_BuildingsState.buildings[buildingID].animationFrame
            = (char)DAT_BuildingDefinedData
                  .BadBuildingGallowsAnimationFrames[DAT_BuildingsState.buildings[buildingID].animationIndex];
        if (DAT_BuildingsState.buildings[buildingID].animationFrame <= 0) {
            DAT_BuildingsState.buildings[buildingID].animationIndex = 0;
            DAT_BuildingsState.buildings[buildingID].animationFrame = 1;
        }
        if (DAT_BuildingsState.buildings[buildingID].buildingIsVisuallyActive
            != DAT_BuildingsState.buildings[buildingID].oldVisualActiveState) {
            DAT_TileMapState.updateBuildingGraphicsLayer(buildingID);
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState
                = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive;
        }
    }

}
}
