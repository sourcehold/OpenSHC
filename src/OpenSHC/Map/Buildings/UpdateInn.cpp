#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00415700
    // FUNCTION: STRONGHOLDCRUSADER 0x004156F0
    void Buildings::UpdateInn()
    {
        int const owner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 1;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIncrement = 1;
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        int const workerID = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[0];
        if (workerID == 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 0;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagonsOfAleOrCheeseOrReleaseDogs != 0
            || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].drunkardSpawnCountdown != 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 1;
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 0;
        }
        int const visuallyActive = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive;
        DAT_BuildingsState.updateVisuallyActiveState(DAT_CurrentBuildingID);

        // InnAnimationFrames* are declared byte, but the original reads them signed
        if (visuallyActive != 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1
                = (char)DAT_BuildingDefinedData
                      .InnAnimationFrames4[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame];
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1
                    = (char)DAT_BuildingDefinedData.InnAnimationFrames4[0];
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame += 1;
            }
            // The original clears the sprite it just animated
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 0;
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].drunkardSpawnCountdown != 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2
                    = (char)DAT_BuildingDefinedData.InnAnimationFrames3
                          [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1];
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2
                    = (char)DAT_BuildingDefinedData.InnAnimationFrames2
                          [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1];
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2
                    = (char)DAT_BuildingDefinedData.InnAnimationFrames2[0];
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 += 1;
            }
            if (DAT_UnitsState.units[workerID].state.innkeeper == OpenSHC::Map::Units::States::USIK_SERVING_IN_INN) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3
                    = (char)DAT_BuildingDefinedData.InnAnimationFrames1
                          [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2];
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 == 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3
                        = (char)DAT_BuildingDefinedData.InnAnimationFrames1[0];
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 += 1;
                }
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].drunkardSpawnCountdown != 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].drunkardSpawnCountdown -= 1;
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].drunkardSpawnCountdown == 0) {
                    DAT_GameState.spawnDrunkard(DAT_CurrentBuildingID);
                }
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4
                    = (char)DAT_BuildingDefinedData.InnAnimationFrames5
                          [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3];
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4 == 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 = 0;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4
                        = (char)DAT_BuildingDefinedData.InnAnimationFrames5[0];
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 += 1;
                }
            }
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4 = 0;
        }

        // aleTracker counts the ticks towards the next flagon drunk
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagonsOfAleOrCheeseOrReleaseDogs > 0) {
            if (workerID != 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].aleTracker += 1;
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].aleTracker
                    >= DAT_GameState.playerDataArray[owner].aleRate) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].aleTracker = 0;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagonsOfAleOrCheeseOrReleaseDogs -= 1;
                }
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagonsOfAleOrCheeseOrReleaseDogs > 0
                && DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[0] != 0) {
                DAT_GameState.playerDataArray[owner].workingInnsCount += 1;
            }
        }
        DAT_GameState.playerDataArray[owner].countInns += 1;
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive
            != DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState) {
            DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState
                = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive;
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
