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
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00420A40
    // FUNCTION: STRONGHOLDCRUSADER 0x00420A30
    void Buildings::UpdateDogCage()
    {
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        int const buildingID = DAT_CurrentBuildingID;
        DAT_GameState.playerDataArray[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner].dogCageCount += 1;
        int unitCount = 0;
        int dogCount = 0;
        for (int i = 0; i < 4; ++i) {
            int const unitID = DAT_BuildingsState.buildings[buildingID].insideUnitID[i];
            if (unitID != 0
                && DAT_BuildingsState.buildings[buildingID].insideUnitUID[i] == DAT_UnitsState.units[unitID].uid) {
                ++unitCount;
                // counts the dogs still waiting in the kennel
                if (DAT_UnitsState.units[unitID].state.cageDog == OpenSHC::Map::Units::States::USCD_WAITING_IN_KENNEL) {
                    ++dogCount;
                }
            }
        }
        if (unitCount != 0) {
            if (dogCount != 0) {
                // assignment via a local stack pointer is required for a closer match
                int* displayOwnerFlagPtr = &DAT_BuildingsState.buildings[buildingID].displayOwnerFlag;
                *displayOwnerFlagPtr = 0;
                DAT_BuildingsState.buildings[buildingID].renderBlendStrength = 0;
                DAT_BuildingsState.updateBuildingSignpostCounter(buildingID, 1);
                // assignment via a local stack pointer is required for a closer match
                short* renderAnimationPtr2 = &DAT_BuildingsState.buildings[buildingID].renderAnimation;
                *renderAnimationPtr2 = 1;
                DAT_BuildingsState.buildings[buildingID].animationFrame
                    = (char)DAT_BuildingDefinedData
                          .DogCageAnimationFrames[DAT_BuildingsState.buildings[buildingID].animationIndex];
                if (DAT_BuildingsState.buildings[buildingID].animationFrame <= 0) {
                    // assignment via a local stack pointer is required for a closer match
                    short* animationIndexPtr = &DAT_BuildingsState.buildings[buildingID].animationIndex;
                    *animationIndexPtr = 0;
                    DAT_BuildingsState.buildings[buildingID].animationFrame = 1;
                }
            } else {
                // assignment via a local stack pointer is required for a closer match
                short* renderAnimationPtr5 = &DAT_BuildingsState.buildings[buildingID].renderAnimation;
                *renderAnimationPtr5 = 0;
                DAT_BuildingsState.buildings[buildingID].displayOwnerFlag = 0;
            }
        } else {
            // assignment via a local stack pointer is required for 100% match
            short* renderAnimationPtr = &DAT_BuildingsState.buildings[buildingID].renderAnimation;
            *renderAnimationPtr = 0;
            DAT_BuildingsState.buildings[buildingID].displayOwnerFlag = 0;
            DAT_TileMapState.showNoRubbleWhenDestroyingBuilding = 1;
            DAT_BuildingsState.destroyBuilding(buildingID);
        }
    }

}
}
