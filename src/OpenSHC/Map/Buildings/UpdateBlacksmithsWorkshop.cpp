#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004130E0
    // FUNCTION: STRONGHOLDCRUSADER 0x004130D0
    void Buildings::UpdateBlacksmithsWorkshop()
    {
        int const owner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].field_0x1c2 = 1;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workers[0] != 0;
        DAT_GameState.playerDataArray[owner].countArmorersAndBlacksmiths += 1;
        if (((DAT_BuildingsState.buildings[DAT_CurrentBuildingID].uid + DAT_GameCore.mapTimeInTicks) & 0xff) == 0) {
            DAT_TileMapState.updateBuildingPlacementRotationPreview(
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y);
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingVariation = DAT_TileMapState.uiBuildingRotation;
        }

        BOOLEnum animationDone = FALSE;
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].producedItemTypeNext
            == OpenSHC::Game::Resources::RT_SWORD) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 0) {
                char const frame = DAT_BuildingDefinedData.BlacksmithsWorkshopAnimationFrames3
                                       [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                if (frame <= 0) {
                    animationDone = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 24;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 1) {
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0
                    && (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 24
                        || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 34
                        || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 44)) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_BS_ANVIL);
                }
                char const frame = DAT_BuildingDefinedData.BlacksmithsWorkshopAnimationFrames6
                                       [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                if (frame <= 0) {
                    animationDone = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 24;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 2) {
                char const frame = DAT_BuildingDefinedData.BlacksmithsWorkshopAnimationFrames4
                                       [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                if (frame <= 0) {
                    animationDone = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 24;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 3) {
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0
                    && (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 24
                        || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 34
                        || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 44)) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_BS_ANVIL);
                }
                char const frame = DAT_BuildingDefinedData.BlacksmithsWorkshopAnimationFrames6
                                       [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                if (frame <= 0) {
                    animationDone = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 24;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 4) {
                char const frame = DAT_BuildingDefinedData.BlacksmithsWorkshopAnimationFrames5
                                       [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                if (frame <= 0) {
                    animationDone = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 24;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 5) {
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0
                    && (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 24
                        || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 34
                        || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 44)) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_BS_ANVIL);
                }
                char const frame = DAT_BuildingDefinedData.BlacksmithsWorkshopAnimationFrames6
                                       [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                if (frame <= 0) {
                    animationDone = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 24;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 6) {
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0
                    && (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 24
                        || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 34
                        || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 44)) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_BS_ANVIL);
                }
                char const frame = DAT_BuildingDefinedData.BlacksmithsWorkshopAnimationFrames6
                                       [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                if (frame <= 0) {
                    animationDone = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 24;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 7) {
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0
                    && (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 30)) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_BS_COOL);
                }
                char const frame = DAT_BuildingDefinedData.BlacksmithsWorkshopAnimationFrames7
                                       [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                if (frame <= 0) {
                    animationDone = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 24;
                }
            }
            if (animationDone) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 1;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 1) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state
                        = DAT_GameSynchronyState.currentGameMode != 0 ? 6 : 2;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 2) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 3;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 3) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 4;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 4) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 5;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 5) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 6;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 6) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 7;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 7) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationCycleCount += 1;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationCycleCompleted = 1;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 0;
                }
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].producedItemTypeNext
            == OpenSHC::Game::Resources::RT_MACE) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 0) {
                if (DAT_GameSynchronyState.currentGameMode == 0) {
                    if (DAT_BuildingDefinedData.BlacksmithsWorkshopAnimationFrames8
                            [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex]
                        <= 0) {
                        animationDone = TRUE;
                    } else {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame
                            = DAT_BuildingDefinedData.BlacksmithsWorkshopAnimationFrames8
                                  [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex]
                            + 110;
                    }
                } else {
                    if (DAT_BuildingDefinedData.BlacksmithsWorkshopAnimationFrames11
                            [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex]
                        <= 0) {
                        animationDone = TRUE;
                    } else {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame
                            = DAT_BuildingDefinedData.BlacksmithsWorkshopAnimationFrames11
                                  [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex]
                            + 110;
                    }
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 1) {
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0
                    && (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 24)) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_BS_POUR);
                }
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0
                    && (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 60)) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_BS_OPEN);
                }
                char const frame = DAT_BuildingDefinedData.BlacksmithsWorkshopAnimationFrames9
                                       [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                if (frame <= 0) {
                    animationDone = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 110;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 2) {
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0
                    && (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 5
                        || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 30
                        || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 55
                        || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 80
                        || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 109)) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_BS_FILE);
                }
                if (DAT_GameSynchronyState.currentGameMode == 0) {
                    if (DAT_BuildingDefinedData.BlacksmithsWorkshopAnimationFrames10
                            [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex]
                        <= 0) {
                        animationDone = TRUE;
                    } else {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame
                            = DAT_BuildingDefinedData.BlacksmithsWorkshopAnimationFrames10
                                  [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex]
                            + 175;
                    }
                } else {
                    if (DAT_BuildingDefinedData.BlacksmithsWorkshopAnimationFrames12
                            [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex]
                        <= 0) {
                        animationDone = TRUE;
                    } else {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame
                            = DAT_BuildingDefinedData.BlacksmithsWorkshopAnimationFrames12
                                  [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex]
                            + 175;
                    }
                }
            }
            if (animationDone) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 1;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 1) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 2;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 2) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationCycleCount += 1;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationCycleCompleted = 1;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 0;
                }
            }
        }

        int const workerID = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[0];
        if (workerID != 0) {
            if (DAT_UnitsState.units[workerID].state.blacksmith == OpenSHC::Map::Units::States::USBS_LOADING_IRON) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 1;
            } else if (DAT_UnitsState.units[workerID].state.blacksmith
                == OpenSHC::Map::Units::States::USBS_FORGING_WEAPON) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 1;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 0;
            }
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 0;
        }
        int const visuallyActive = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive;
        DAT_BuildingsState.updateVisuallyActiveState(DAT_CurrentBuildingID);
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive
            != DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState) {
            DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState
                = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive;
        }

        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 1;
        if (visuallyActive == 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 0;
        } else {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame += 1;
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 == 0) {
                if (DAT_BuildingDefinedData.BlacksmithsWorkshopAnimationFrames1
                        [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame]
                    <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame = 0;
                    if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 0) {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 = 0;
                    } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 2) {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 = 0;
                    } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 4) {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 = 0;
                    } else {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 = 1;
                    }
                }
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1
                    = DAT_BuildingDefinedData.BlacksmithsWorkshopAnimationFrames1
                          [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame];
            } else {
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame == 0
                    || DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame == 16) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_BS_BELLOW);
                }
                if (DAT_BuildingDefinedData.BlacksmithsWorkshopAnimationFrames2
                        [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame]
                    <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame = 0;
                    if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 0) {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 = 0;
                    } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 2) {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 = 0;
                    } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 4) {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 = 0;
                    } else {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 = 1;
                    }
                }
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1
                    = DAT_BuildingDefinedData.BlacksmithsWorkshopAnimationFrames2
                          [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame];
            }
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter += 1;
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter > 3) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter = 0;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[0] == 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = 0;
        } else {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 += 1;
            }
            if (DAT_BuildingDefinedData.SecondaryOverlayAnimationFrames
                    [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1]
                <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
            }
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2
                = DAT_BuildingDefinedData.SecondaryOverlayAnimationFrames
                      [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1]
                + 16;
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
