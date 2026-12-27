#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/BuildingsConstants.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00423380
    // FUNCTION: STRONGHOLDCRUSADER 0x00423370
    void Buildings::UpdateHuntersPost()
    {
        BOOLEnum animationDone = FALSE;
        BOOLEnum hunterPresent = FALSE;
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        int const firstWorkerID = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[0];
        if (firstWorkerID != 0
            && DAT_UnitsState.units[firstWorkerID].uid
                == DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerUID[0]) {
            hunterPresent = TRUE;
        }
        int const secondWorkerID = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[1];
        if (secondWorkerID != 0
            && DAT_UnitsState.units[secondWorkerID].uid
                == DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerUID[1]
            && (DAT_UnitsState.units[secondWorkerID].unitType == OpenSHC::Map::Units::UT_BURNINGMAN
                || DAT_UnitsState.units[secondWorkerID].unitType == OpenSHC::Map::Units::UT_BURNING_ANIMAL_BIG
                || DAT_UnitsState.units[secondWorkerID].unitType == OpenSHC::Map::Units::UT_BURNING_ANIMAL_SMALL)) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].burningWorkerCountdown
                = Buildings::HDR_TICKS_AFTER_BURNING;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].burningWorkerCountdown > 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].burningWorkerCountdown -= 1;
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workers[0] != 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 1;
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].numberOfAnimals == 0 && hunterPresent
            && DAT_BuildingsState.buildings[DAT_CurrentBuildingID].burningWorkerCountdown == 0) {
            DAT_BuildingsState.buildingIsAccessible(DAT_CurrentBuildingID, 0);
            DAT_BuildingsState.determineBuildingEntranceFromKeepArea(DAT_CurrentBuildingID, 2, 0);
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingEntryX != 0
                && DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingEntryY != 0) {
                int const unitID = DAT_UnitsState.spawnUnit(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner,
                    0, DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingEntryX * 8,
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingEntryY * 8,
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].terrainHeight,
                    OpenSHC::Map::Units::UT_HUNTERDOG);
                if (unitID != 0) {
                    DAT_UnitsState.units[unitID].targetX_2
                        = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingEntryX;
                    DAT_UnitsState.units[unitID].targetY_2
                        = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingEntryY;
                    DAT_BuildingsState.determineBuildingEntranceFromKeepArea(DAT_CurrentBuildingID, 1, 0);
                    DAT_UnitsState.units[unitID].workplaceBuildingUID
                        = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].uid;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[1] = unitID;
                    DAT_UnitsState.units[unitID].workplaceBuildingID_1 = DAT_CurrentBuildingID;
                    DAT_UnitsState.units[unitID].state.generic = OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE;
                    DAT_UnitsState.units[unitID].substate = -1;
                    DAT_UnitsState.units[unitID].facingDirection = 4;
                    DAT_UnitsState.units[unitID].disappearFadeAlphaCountdown = 32;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerUID[1] = DAT_UnitsState.units[unitID].uid;
                    DAT_UnitsState.units[unitID].workerIndex = 1;
                    DAT_UnitsState.units[unitID].buildingID = DAT_CurrentBuildingID;
                }
            }
        }

        // HuntersPostAnimationFrames1/3 are declared byte, but the original reads them signed
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation != 0) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 0) {
                char const frame = (char)DAT_BuildingDefinedData.HuntersPostAnimationFrames1
                                       [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                if (frame <= 0) {
                    animationDone = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame;
                }
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength
                    = (16 - DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex) * 2;
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 0;
                    animationDone = TRUE;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state >= 1
                && DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state <= 6) {
                if (DAT_BuildingDefinedData
                        .HuntersPostAnimationFrames2[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex]
                    <= 0) {
                    animationDone = TRUE;
                    DAT_BuildingsState.addResourceToStockpile(DAT_CurrentBuildingID,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].uid, OpenSHC::Game::Resources::RT_MEAT,
                        Buildings::WPO_HUNTERS_POST_MEAT, Buildings::WPS_HUNTERS_POST_MEAT, 1);
                } else {
                    if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0
                        && DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 4) {
                        DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_HUNTER_CUT);
                    }
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame
                        = DAT_BuildingDefinedData.HuntersPostAnimationFrames2
                              [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                }
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 0;
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 7) {
                char const frame = (char)DAT_BuildingDefinedData.HuntersPostAnimationFrames3
                                       [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
                if (frame <= 0) {
                    animationDone = TRUE;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame;
                }
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength
                    = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex * 2;
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength >= 32) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 32;
                    animationDone = TRUE;
                }
            }
            if (animationDone) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 1;
                } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 1) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 2;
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
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength > 31) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 31;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength < 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 0;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_MEAT] == 1) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 20;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_MEAT]
            == 2) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 21;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_MEAT]
            == 3) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 22;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_MEAT]
            == 4) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 23;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_MEAT]
            == 5) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 24;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_MEAT]
            == 6) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 25;
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 0;
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].numberOfAnimals = 0;
        // Faithful to the original, which stores the value it just compared against
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[1] == 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[1] = 0;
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
