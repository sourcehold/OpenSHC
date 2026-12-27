#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00410D30
    // FUNCTION: STRONGHOLDCRUSADER 0x00410D20
    void Buildings::UpdateWoodcuttersHut()
    {
        int const owner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workers[0] != 0;
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].currentlyNeededEmployeeCount != 0) {
            DAT_GameState.playerDataArray[owner].countWoodcutters += 1;
        } else {
            DAT_GameState.playerDataArray[owner].noLabourerBuildingCount += 1;
        }
        if (DAT_AICState.destroyBuildingIfNoWorker(DAT_CurrentBuildingID) != FALSE) {
            return;
        }
        int const buildingID = DAT_CurrentBuildingID;
        if (DAT_BuildingsState.buildings[buildingID].isAIVPlaced != 0) {
            DAT_BuildingsState.buildings[buildingID].treePathLength = 0;
        }
        if (DAT_BuildingsState.buildings[buildingID].treePathLength
            > DAT_GameState.playerDataArray[owner].longestWoodcutterPathLength) {
            DAT_GameState.playerDataArray[owner].longestWoodcutterPathLength
                = DAT_BuildingsState.buildings[buildingID].treePathLength;
            DAT_GameState.playerDataArray[owner].longestWoodcutterPathBuildingID = buildingID;
        }
        DAT_AICState.addBuildingToTargetableBuildings(buildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        if ((char)DAT_BuildingDefinedData
                .WoodcuttersHutAnimationFrames[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex]
            <= 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationCycleCount += 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationCycleCompleted = 1;
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame
            = (char)DAT_BuildingDefinedData
                  .WoodcuttersHutAnimationFrames[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame == 16
            && DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0) {
            DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_SAW);
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 1;
        // GMFirstPictureIndex[67] is the first picture of the woodcutter's log piles.
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[1] != 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1
                = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[1] + GMFirstPictureIndex[67] + 18;
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 0;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[2] != 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2
                = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[2] + GMFirstPictureIndex[67] + 21;
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = 0;
        }
        if (DAT_GameSynchronyState.currentGameMode != 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage += 1;
            if (DAT_BuildingDefinedData.SharedOverlayAnimationFrames
                    [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage / 2]
                <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage = 0;
            }
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].overlayImageID
                = DAT_BuildingDefinedData.SharedOverlayAnimationFrames
                      [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagSlot.overlayImage / 2];
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].overlayImageID = 0;
        }
    }

}
}
