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

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00419180
    // FUNCTION: STRONGHOLDCRUSADER 0x00419190
    void Buildings::UpdateBadBuildingDungeon()
    {
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        int const buildingID = DAT_CurrentBuildingID;
        int const owner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
        // assignment via a local stack pointer is required for 100% match
        int* playerColorUnkPtr = &DAT_BuildingsState.buildings[buildingID].renderColorPlayerID;
        *playerColorUnkPtr = 0;
        // assignment via a local stack pointer is required for 100% match
        int* displayOwnerFlagPtr = &DAT_BuildingsState.buildings[buildingID].displayOwnerFlag;
        *displayOwnerFlagPtr = 0;
        DAT_BuildingsState.buildings[buildingID].renderBlendStrength = 0;
        DAT_BuildingsState.updateBuildingSignpostCounter(buildingID, 1);
        int const fear = DAT_GameState.playerDataArray[owner].fearFactorLevel;
        if (fear <= -4) {
            DAT_BuildingsState.buildings[buildingID].renderAnimation = 1;
            DAT_BuildingsState.buildings[buildingID].buildingIsVisuallyActive = 1;
        } else {
            DAT_BuildingsState.buildings[buildingID].renderAnimation = 0;
            if (fear <= -2) {
                DAT_BuildingsState.buildings[buildingID].buildingIsVisuallyActive = 1;
            } else {
                DAT_BuildingsState.buildings[buildingID].buildingIsVisuallyActive = 0;
            }
        }
        DAT_BuildingsState.buildings[buildingID].animationFrame
            = (char)DAT_BuildingDefinedData
                  .BadBuildingDungeonAnimationFrames[DAT_BuildingsState.buildings[buildingID].animationIndex];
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
