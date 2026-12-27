#include "../Buildings.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00415F30
    // FUNCTION: STRONGHOLDCRUSADER 0x00415E80
    void Buildings::UpdateOilSmelter()
    {
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag = 1;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationCycleCompleted = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].currentEmployeeCount = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter += 1;
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter > 1) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter = 0;
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].buildingIsVisuallyActive = 1;

        // OilSmelterAnimationFrames* are declared byte, but the original reads them signed
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 2;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 1) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = 0;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 2) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetX = -16;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetY = -92;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 31;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 3;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 3) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetX = -16;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetY = -92;
            int const frame
                = (char)DAT_BuildingDefinedData
                      .OilSmelterAnimationFrames1[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
            if (frame <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 4;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 32;
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 4;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength -= 1;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 4) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetX = -16;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetY = -92;
            int const frame
                = (char)DAT_BuildingDefinedData
                      .OilSmelterAnimationFrames2[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
            if (frame <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 5;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 32;
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 28
                && DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 = 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_PITCH] += 1;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 5) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetX = -16;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetY = -92;
            int const frame
                = (char)DAT_BuildingDefinedData
                      .OilSmelterAnimationFrames3[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
            if (frame > 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame + 32;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationCycleCompleted = 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 1;
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength < 31) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength += 1;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationCycleCompleted = 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 1;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 6) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetX = -72;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetY = -84;
            int const frame
                = (char)DAT_BuildingDefinedData
                      .OilSmelterAnimationFrames4[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
            if (frame <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 7;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame;
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 7;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength -= 1;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 7) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0
                && DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 10) {
                DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_POT_OPEN);
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationActive != 0
                && DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex == 13) {
                DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_OIL_REFILL);
            }
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetX = -72;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetY = -84;
            int const frame
                = (char)DAT_BuildingDefinedData
                      .OilSmelterAnimationFrames5[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
            if (frame <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 8;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_PITCH] -= 1;
                int const engineerID = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].engineerUnitID;
                if (engineerID != 0 && DAT_UnitsState.units[engineerID].unitType == OpenSHC::Map::Units::UT_E_ENGINEER
                    && DAT_UnitsState.units[engineerID].state.engineer
                        == OpenSHC::Map::Units::States::USEN_WORKING_AT_OIL_SMELTER) {
                    DAT_UnitsState.units[engineerID].resourceToDeposit = 1;
                }
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state == 8) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetX = -72;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].spriteOffetY = -84;
            int const frame
                = (char)DAT_BuildingDefinedData
                      .OilSmelterAnimationFrames6[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex];
            if (frame <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationCycleCompleted = 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 1;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationFrame = frame;
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength < 31) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength += 1;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationIndex = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationCycleCompleted = 1;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].state = 1;
            }
        }

        int smoke;
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_PITCH] >= 1) {
            smoke = (char)DAT_BuildingDefinedData.OilSmelterAnimationFrames8
                        [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame];
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame += 1;
        } else {
            smoke = (char)DAT_BuildingDefinedData.OilSmelterAnimationFrames7
                        [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame];
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame += 1;
        }
        if (smoke <= 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame = 0;
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = smoke + 61;
        }

        // The pot shows one of nine fill levels, or the flare-up after a refill
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 == 1) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 == 1) {
                DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_POT_FLARE_UP);
            }
            int const frame = (char)DAT_BuildingDefinedData.OilSmelterAnimationFrames10
                                  [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1];
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 += 1;
            if (frame <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationState1 = 0;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = frame + 122;
            }
        } else {
            int const pitch
                = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_PITCH];
            if (pitch <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
            } else if (pitch <= 1) {
                int const frame = (char)DAT_BuildingDefinedData.OilSmelterAnimationFrames9
                                      [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1];
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 += 1;
                if (frame <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = frame + 77;
                }
            } else if (pitch <= 2) {
                int const frame = (char)DAT_BuildingDefinedData.OilSmelterAnimationFrames9
                                      [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1];
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 += 1;
                if (frame <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = frame + 82;
                }
            } else if (pitch <= 3) {
                int const frame = (char)DAT_BuildingDefinedData.OilSmelterAnimationFrames9
                                      [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1];
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 += 1;
                if (frame <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = frame + 87;
                }
            } else if (pitch <= 4) {
                int const frame = (char)DAT_BuildingDefinedData.OilSmelterAnimationFrames9
                                      [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1];
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 += 1;
                if (frame <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = frame + 92;
                }
            } else if (pitch <= 5) {
                int const frame = (char)DAT_BuildingDefinedData.OilSmelterAnimationFrames9
                                      [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1];
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 += 1;
                if (frame <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = frame + 97;
                }
            } else if (pitch <= 6) {
                int const frame = (char)DAT_BuildingDefinedData.OilSmelterAnimationFrames9
                                      [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1];
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 += 1;
                if (frame <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = frame + 102;
                }
            } else if (pitch <= 7) {
                int const frame = (char)DAT_BuildingDefinedData.OilSmelterAnimationFrames9
                                      [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1];
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 += 1;
                if (frame <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = frame + 107;
                }
            } else if (pitch <= 8) {
                int const frame = (char)DAT_BuildingDefinedData.OilSmelterAnimationFrames9
                                      [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1];
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 += 1;
                if (frame <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = frame + 112;
                }
            } else {
                int const frame = (char)DAT_BuildingDefinedData.OilSmelterAnimationFrames9
                                      [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1];
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 += 1;
                if (frame <= 0) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
                } else {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = frame + 117;
                }
            }
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState == -1) {
            DAT_TileMapState.updateBuildingGraphicsLayer(DAT_CurrentBuildingID);
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].oldVisualActiveState = 0;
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
