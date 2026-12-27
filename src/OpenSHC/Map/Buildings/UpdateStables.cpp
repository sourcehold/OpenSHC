#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/BuildingsConstants.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00417590
    // FUNCTION: STRONGHOLDCRUSADER 0x004174E0
    void Buildings::UpdateStables()
    {
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 0;
        DAT_BuildingsState.validateBuildingTetheredUnits(DAT_CurrentBuildingID);
        // Breed horses up to the stable's limit
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].numberOfAnimals < Buildings::SHB_MAX_HORSES) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer += 1;
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer > Buildings::SHB_TICKS_PER_HORSE) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].numberOfAnimals += 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer = 0;
                DAT_GameState.recountStablesAndHorses();
            }
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 1;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter += 1;
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter > 5) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter = 0;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter >= 1) {
            return;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].numberOfAnimals > 0) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].garrisonTarget_OR_tetheredUnitCount > 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 42;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame += 1;
                if (DAT_BuildingDefinedData
                        .StablesAnimationFrames[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame]
                    <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame = 0;
                }
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1
                    = DAT_BuildingDefinedData.StablesAnimationFrames[DAT_BuildingsState.buildings[DAT_CurrentBuildingID]
                            .stateAnimationFrame];
            }
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 0;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].numberOfAnimals > 1) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].garrisonTarget_OR_tetheredUnitCount > 1) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = 41;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 += 1;
                if (DAT_BuildingDefinedData.StablesAnimationFrames[DAT_BuildingsState.buildings[DAT_CurrentBuildingID]
                            .extraAnimationFrame1]
                    <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
                }
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2
                    = DAT_BuildingDefinedData.StablesAnimationFrames[DAT_BuildingsState.buildings[DAT_CurrentBuildingID]
                            .extraAnimationFrame1];
            }
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = 0;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].numberOfAnimals > 2) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].garrisonTarget_OR_tetheredUnitCount > 2) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = 40;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 += 1;
                if (DAT_BuildingDefinedData.StablesAnimationFrames[DAT_BuildingsState.buildings[DAT_CurrentBuildingID]
                            .extraAnimationFrame2]
                    <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
                }
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3
                    = DAT_BuildingDefinedData.StablesAnimationFrames[DAT_BuildingsState.buildings[DAT_CurrentBuildingID]
                            .extraAnimationFrame2];
            }
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = 0;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].numberOfAnimals > 3) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].garrisonTarget_OR_tetheredUnitCount > 3) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4 = 39;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 += 1;
                if (DAT_BuildingDefinedData.StablesAnimationFrames[DAT_BuildingsState.buildings[DAT_CurrentBuildingID]
                            .extraAnimationFrame3]
                    <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 = 0;
                }
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4
                    = DAT_BuildingDefinedData.StablesAnimationFrames[DAT_BuildingsState.buildings[DAT_CurrentBuildingID]
                            .extraAnimationFrame3];
            }
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4 = 0;
        }
        if (DAT_GameSynchronyState.currentGameMode != 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 1;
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
