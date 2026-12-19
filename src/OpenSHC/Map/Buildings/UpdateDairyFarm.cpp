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
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentBuildingID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x004167E0
    void Buildings::UpdateDairyFarm()
    {
        int const owner = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].owner;
        DAT_GameState.playerDataArray[owner].countFarms += 1;
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workers[0] == 0) {
            DAT_GameState.playerDataArray[owner].farmsWithoutWorkers += 1;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].numberOfAnimals > 0) {
            DAT_GameState.playerDataArray[owner].noCowsTracker = 0;
        }
        DAT_AICState.addBuildingToTargetableBuildings(DAT_CurrentBuildingID);
        DAT_GameState.addBuildingInRegistry(DAT_CurrentBuildingID);
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderAnimation = 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].displayOwnerFlag
            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workers[0] != 0;
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter += 1;
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter > 1) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].animationTickCounter = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame += 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 += 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 += 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame3 += 1;
        }
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagonsOfAleOrCheeseOrReleaseDogs != 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagonsOfAleOrCheeseOrReleaseDogs -= 1;
        }

        // Stage 0 waits, 1-2 bring in a new cow, 3-6 milk one and make a cheese. The animation tables are declared
        // byte, but the original reads them signed
        if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workers[0] == 0) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].dairyProductionStage = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4 = 0;
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].dairyProductionStage == 0) {
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].numberOfAnimals < Buildings::DFH_MAX_COWS
                && DAT_BuildingsState.buildings[DAT_CurrentBuildingID].flagonsOfAleOrCheeseOrReleaseDogs == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer += 1;
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer
                    > Buildings::DFH_TICKS_PER_NEW_COW) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].dairyProductionStage = 1;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer = 0;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 32;
                }
            } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID]
                           .resources[OpenSHC::Game::Resources::RT_CHEESE]
                == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer += 1;
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer
                    > Buildings::DFH_TICKS_BETWEEN_MILKINGS) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerRotationIndex += 1;
                    if ((char)DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerRotationIndex > 3) {
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerRotationIndex = 1;
                    }
                    int const slot = (char)DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerRotationIndex;
                    int const cowID = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[slot];
                    if (cowID == 0
                        || DAT_UnitsState.units[cowID].uid
                            != DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerUID[slot]) {
                        return;
                    }
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].actionTimer = 0;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].dairyProductionStage = 3;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 32;
                    DAT_UnitsState.units[cowID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                    DAT_UnitsState.units[cowID].animationCycleNumber = 0;
                    DAT_UnitsState.units[cowID].engineerManningSiegeStateRef_checkType = 1;
                }
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].dairyProductionStage == 1) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 70;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength -= 1;
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].dairyProductionStage = 2;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].dairyProductionStage == 2) {
            char const frame = (char)DAT_BuildingDefinedData.DairyFarmAnimationFrames1
                                   [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame];
            if (frame == 24) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength += 1;
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength >= 32) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 32;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame = 0;
                    // Find a free cow slot, or free the first one whose cow is gone
                    int slot;
                    if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[1] == 0) {
                        slot = 0;
                    } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[2] == 0) {
                        slot = 1;
                    } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[3] == 0) {
                        slot = 2;
                    } else {
                        slot = 0;
                        for (int i = 1; i < 4; ++i) {
                            int const workerID = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[i];
                            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerUID[i]
                                    != DAT_UnitsState.units[workerID].uid
                                || DAT_UnitsState.units[workerID].logicalState == OpenSHC::Map::Units::ULS_REMOVE) {
                                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[i] = 0;
                                slot = i - 1;
                                break;
                            }
                        }
                    }
                    int const tile = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].tileRefs[slot];
                    int const tileY = DAT_ViewportRenderState.tileTranslationMatrix_YComponent[tile];
                    int const tileX = tile - DAT_ViewportRenderState.translationMatrix[tileY].addXgetTile;
                    int const cowID = DAT_UnitsState.spawnUnit(owner, 0, tileX * 8, tileY * 8,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].terrainHeight, OpenSHC::Map::Units::UT_COW);
                    if (cowID != 0) {
                        DAT_GameState.playerDataArray[owner].availableCows += 1;
                        DAT_UnitsState.units[cowID].workplaceBuildingUID
                            = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].uid;
                        // The field is declared byte, but the original stores -1 as a signed char: it shares one
                        // register holding -1 with the substate store
                        *(char*)&DAT_UnitsState.units[cowID].engineerManningSiegeStateRef_checkType = -1;
                        DAT_UnitsState.units[cowID].substate = -1;
                        DAT_UnitsState.units[cowID].workplaceBuildingID_1 = DAT_CurrentBuildingID;
                        DAT_UnitsState.units[cowID].idInTribe = slot;
                        DAT_UnitsState.units[cowID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                        DAT_UnitsState.units[cowID].disappearFadeAlphaCountdown = 32;
                        DAT_UnitsState.units[cowID].facingDirection = DAT_UnitsState.units[cowID].fixedRng & 7;
                        DAT_UnitsState.units[cowID].animationCycleNumber = 0;
                        if (slot == 0) {
                            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[1] = cowID;
                            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerUID[1]
                                = DAT_UnitsState.units[cowID].uid;
                            DAT_UnitsState.units[cowID].workerIndex = 1;
                            DAT_UnitsState.units[cowID].buildingID = DAT_CurrentBuildingID;
                        } else if (slot == 1) {
                            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[2] = cowID;
                            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerUID[2]
                                = DAT_UnitsState.units[cowID].uid;
                            DAT_UnitsState.units[cowID].workerIndex = 2;
                            DAT_UnitsState.units[cowID].buildingID = DAT_CurrentBuildingID;
                        } else if (slot == 2) {
                            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[3] = cowID;
                            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerUID[3]
                                = DAT_UnitsState.units[cowID].uid;
                            DAT_UnitsState.units[cowID].workerIndex = 3;
                            DAT_UnitsState.units[cowID].buildingID = DAT_CurrentBuildingID;
                        }
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].dairyProductionStage = 0;
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 0;
                    }
                }
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = frame + 55;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 0;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].dairyProductionStage == 3) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 16;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = 28;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength -= 1;
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength <= 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].dairyProductionStage = 4;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].dairyProductionStage == 4) {
            if (DAT_BuildingDefinedData
                    .DairyFarmAnimationFrames3[DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1]
                == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = 48;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 16;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength += 1;
                if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength >= 32) {
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 32;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].dairyProductionStage = 5;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 0;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame = 0;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = 0;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
                }
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1
                    = (char)DAT_BuildingDefinedData.DairyFarmAnimationFrames2
                          [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame];
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2
                    = (char)DAT_BuildingDefinedData.DairyFarmAnimationFrames3
                          [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1]
                    + 16;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 0;
                int const milk = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1;
                if (milk / 12 < 30 && milk % 12 == 10) {
                    DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_COW_MILK);
                }
            }
            if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 == 368) {
                DAT_SFXState.playSFXAtLocation(DAT_BuildingsState.buildings[DAT_CurrentBuildingID].x,
                    DAT_BuildingsState.buildings[DAT_CurrentBuildingID].y, OpenSHC::DE::SHCDE::FX_MILK_POUR);
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].dairyProductionStage == 5) {
            char const frame = (char)DAT_BuildingDefinedData.DairyFarmAnimationFrames4
                                   [DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2];
            if (frame == 0) {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = 54;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].dairyProductionStage = 6;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
            } else {
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = frame + 47;
                DAT_BuildingsState.buildings[DAT_CurrentBuildingID].renderBlendStrength = 0;
            }
        } else if (DAT_BuildingsState.buildings[DAT_CurrentBuildingID].dairyProductionStage == 6) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite4 = 55;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].resources[OpenSHC::Game::Resources::RT_CHEESE] = 1;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].dairyProductionStage = 0;
        } else {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].stateAnimationFrame = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite1 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame1 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite2 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationFrame2 = 0;
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].extraAnimationSprite3 = 0;
        }
        if (DAT_BuildingsState.tileGraphicsRefreshCountdown != 0) {
            DAT_BuildingsState.updateBuildingAreaTileGraphics(DAT_CurrentBuildingID);
        }
        DAT_BuildingsState.buildings[DAT_CurrentBuildingID].numberOfAnimals = 0;
        int const cow1 = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[1];
        if (cow1 == 0
            || DAT_UnitsState.units[cow1].uid != DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerUID[1]) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[1] = 0;
        }
        int const cow2 = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[2];
        if (cow2 == 0
            || DAT_UnitsState.units[cow2].uid != DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerUID[2]) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[2] = 0;
        }
        int const cow3 = DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[3];
        if (cow3 == 0
            || DAT_UnitsState.units[cow3].uid != DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerUID[3]) {
            DAT_BuildingsState.buildings[DAT_CurrentBuildingID].workerID[3] = 0;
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
