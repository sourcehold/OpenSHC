#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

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

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00417030
    // FUNCTION: STRONGHOLDCRUSADER 0x00416F80
    void Buildings::UpdateMill()
    {
        int workerCount = 0;
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workers[0] != 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 1;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter += 1;
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter > 1) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter = 0;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter == 1) {
            return;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workers[0] != 0) {
            workerCount = 1;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workers[1] != 0) {
            workerCount += 1;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workers[2] != 0) {
            workerCount += 1;
        }
        int const unitID = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].unitID;
        if (unitID != 0) {
            if (DAT_UnitsState.units[unitID].logicalState != OpenSHC::Map::Units::ULS_NORMAL) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].unitID = 0;
            }
            if (DAT_UnitsState.units[unitID].unitType != OpenSHC::Map::Units::UT_MILLER) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].unitID = 0;
            }
            if (DAT_UnitsState.units[unitID].state.miller != OpenSHC::Map::Units::States::USM_MILLING_FLOUR) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].unitID = 0;
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].unitID == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 = 0;
            }
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].unitID != 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 1;
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 0;
        }
        int const firstTickInLoop = DAT_BuildingsState.isFirstTickInLoop;
        DAT_BuildingsState.isFirstTickInLoop = 1;
        DAT_BuildingsState.updateVisuallyActiveState(DAT_CurrentBuildingID);
        int const visuallyActive = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive;
        DAT_BuildingsState.isFirstTickInLoop = (BOOLEnum)firstTickInLoop;
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive
            != DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState) {
            DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState
                = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive;
        }

        // The sails slow down as outpostRelatedUnk4 counts down; MillAnimationFrames2..5 are declared byte, but the
        // original reads them signed
        if (workerCount <= 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4 = 1;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer > 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer -= 1;
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer > 50) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 += 1;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer > 30) {
                if ((DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer & 1) == 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 += 1;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer > 20) {
                if ((DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer & 3) == 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 += 1;
                }
            } else if ((DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer & 7) == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 += 1;
            }
            if (DAT_BuildingDefinedData
                    .MillAnimationFrames1[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3]
                <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 = 0;
            }
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4
                = DAT_BuildingDefinedData
                      .MillAnimationFrames1[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3];
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4 = 1;
        }

        BOOLEnum cycleDone = FALSE;
        if (workerCount > 0 && visuallyActive == 0
            && DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer != 0) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer > 50) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame += 1;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer > 30) {
                if ((DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer & 1) == 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame += 1;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer > 20) {
                if ((DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer & 3) == 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame += 1;
                }
            } else if ((DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer & 7) == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame += 1;
            }
            if ((char)DAT_BuildingDefinedData
                    .MillAnimationFrames2[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame]
                <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame = 0;
                cycleDone = TRUE;
            }
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1
                = (char)DAT_BuildingDefinedData
                      .MillAnimationFrames2[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame]
                + 15;
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 0;
        }
        if (cycleDone) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 = 0;
        }
        if (workerCount > 0 && visuallyActive != 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 += 1;
            if ((char)DAT_BuildingDefinedData
                    .MillAnimationFrames3[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1]
                <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
            }
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2
                = (char)DAT_BuildingDefinedData
                      .MillAnimationFrames3[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1]
                + 30;
            // The original overwrites the sprite it just animated
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2
                = DAT_BuildingDefinedData
                      .MillAnimationFrames1[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3]
                + 30;
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = 0;
        }

        BOOLEnum stageDone = FALSE;
        if (workerCount > 0 && DAT_BuildingsState.buildings[DAT_CurrentBuildingID].unitID != 0) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = 46;
                stageDone = TRUE;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 == 1) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 += 1;
                if ((char)DAT_BuildingDefinedData
                        .MillAnimationFrames4[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2]
                    <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
                    stageDone = TRUE;
                }
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3
                    = (char)DAT_BuildingDefinedData.MillAnimationFrames4
                          [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2]
                    + 45;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 == 2) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 += 1;
                if ((char)DAT_BuildingDefinedData
                        .MillAnimationFrames5[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2]
                    <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
                    stageDone = TRUE;
                }
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3
                    = (char)DAT_BuildingDefinedData.MillAnimationFrames5
                          [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2]
                    + 61;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 == 3) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = 46;
                stageDone = TRUE;
            }
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = 0;
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 = 0;
            }
        }
        if (stageDone) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 = 1;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 == 1
                || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 == 2
                || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 == 3) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState2 = 3;
            }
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
