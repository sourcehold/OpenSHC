#include "../Units.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::DE::SHCDE::eSFX;
    using OpenSHC::Game::GameMode;
    using OpenSHC::Map::Units::UnitLogicState;
    using OpenSHC::Map::Units::States::UnitState;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00543130
    // FUNCTION: STRONGHOLDCRUSADER 0x00542D10
    void Units::UpdateCow()
    {
        int const owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        int const building = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedOwnerPlayerIndex = 0;
        DAT_GameState.playerDataArray[owner].nonInteractiveCitizenCount += 1;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
        if (DAT_GameSynchronyState.currentGameMode != OpenSHC::Game::GM_SOLITARY) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementSpeed = 2;
        }
        if (building == 0) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
        } else if (DAT_BuildingsState.buildings[building].uid
            != DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingUID) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
        } else if (DAT_BuildingsState.buildings[building].sleeping) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
        } else if (DAT_BuildingsState.buildings[building].workerID[0] == 0) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
        } else {
            OpenSHC::Map::Units::States::UnitState_CowShort const workerState
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.cow;
            // one arm per state: with the four tests joined by ||, or two arms merged, the match is lost
            if (workerState == OpenSHC::Map::Units::States::USCW_FOLLOWING_TANNER) {
                if (DAT_BuildingsState.buildings[building]
                        .workerID[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workerIndex]
                    == DAT_CurrentUnitSlotID) {
                    DAT_BuildingsState.buildings[building]
                        .workerID[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workerIndex] = 0;
                }
            } else if (workerState == OpenSHC::Map::Units::States::USCW_WAITING_AT_TANNERY) {
                if (DAT_BuildingsState.buildings[building]
                        .workerID[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workerIndex]
                    == DAT_CurrentUnitSlotID) {
                    DAT_BuildingsState.buildings[building]
                        .workerID[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workerIndex] = 0;
                }
            } else if (workerState == OpenSHC::Map::Units::States::USCW_BEING_SLAUGHTERED) {
                if (DAT_BuildingsState.buildings[building]
                        .workerID[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workerIndex]
                    == DAT_CurrentUnitSlotID) {
                    DAT_BuildingsState.buildings[building]
                        .workerID[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workerIndex] = 0;
                }
            } else if (workerState == OpenSHC::Map::Units::States::US_DISAPPEAR) {
                if (DAT_BuildingsState.buildings[building]
                        .workerID[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workerIndex]
                    == DAT_CurrentUnitSlotID) {
                    DAT_BuildingsState.buildings[building]
                        .workerID[DAT_UnitsState.units[DAT_CurrentUnitSlotID].workerIndex] = 0;
                }
            } else {
                DAT_BuildingsState.buildings[building].numberOfAnimals += 1;
            }
        }
        if (DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
            != 0) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300 -= 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                    .digTileX__OR__countCurrentlyManningEnginers__OR__forCowsRandomBelow300
                == 0) {
                DAT_GameState.playerDataArray[owner].availableCows -= 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            }
        }
        OpenSHC::Map::Units::States::UnitState_CowShort const state
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.cow;
        if (state == OpenSHC::Map::Units::States::USCW_GRAZING) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == -1) {
                DAT_UnitsState.sitDownIfStanding(DAT_CurrentUnitSlotID);
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 100) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber == 8
                    && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                    DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_COW_MOO);
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .cowStandUp[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 101) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .cowLieDown[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 106) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .cowLying[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 102) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .cowIdle1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 103) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = (char)DAT_UnitPropertiesDefinedData.animationFrames
                          .cowIdle2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 121
                    + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 8;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            // next idle animation; the cycle is reset once after the chain, not in every arm
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 101) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 106;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 1;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 100) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 102;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 106) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 100;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 102) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 103;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 103) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 101;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
        } else if (state == OpenSHC::Map::Units::States::USCW_GIVING_MILK) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            if (DAT_BuildingsState.buildings[building].dairyProductionStage >= 3
                && DAT_BuildingsState.buildings[building].dairyProductionStage <= 4) {
                return;
            }
            DAT_UnitsState.resetUnitMovementState(DAT_CurrentUnitSlotID);
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = -1;
        } else if (state == OpenSHC::Map::Units::States::USCW_FOLLOWING_TANNER) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 8;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                        .targetedUnitUIDUnk_OR_someAppearTileUnk_OR_buildingUID_OR_pitchDitchUID_OR_entityUID
                    == DAT_UnitsState
                        .units[DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                .targetedUnitID__OR__engineerMannedSiegeEngineRef]
                        .uid
                && DAT_UnitsState
                        .units[DAT_UnitsState.units[DAT_CurrentUnitSlotID]
                                .targetedUnitID__OR__engineerMannedSiegeEngineRef]
                        .dying
                    == 0) {
                if (DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 0;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.cow
                        = OpenSHC::Map::Units::States::USCW_WAITING_AT_TANNERY;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                }
                return;
            }
            DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
            DAT_GameState.playerDataArray[owner].availableCows -= 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
        } else if (state == OpenSHC::Map::Units::States::USCW_WAITING_AT_TANNERY) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker += 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker
                > OpenSHC::Map::Units::TNCW_WAIT_BEFORE_SLAUGHTER) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.cow
                    = OpenSHC::Map::Units::States::USCW_BEING_SLAUGHTERED;
            }
        } else if (state == OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown
                += DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown < 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown >= 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 31;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker += 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker <= 32) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType < 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.cow = OpenSHC::Map::Units::States::USCW_GRAZING;
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType > 0) {
                DAT_UnitsState.commitUnitLocation(DAT_CurrentUnitSlotID);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.cow = OpenSHC::Map::Units::States::USCW_GIVING_MILK;
            }
        } else if (state == OpenSHC::Map::Units::States::USCW_BEING_SLAUGHTERED
            || state == OpenSHC::Map::Units::States::US_DEATH_03
            || state == OpenSHC::Map::Units::States::US_STONE_DEATH_01
            || state == OpenSHC::Map::Units::States::US_DEATH_01) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 4;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = (char)DAT_UnitPropertiesDefinedData.animationFrames
                      .cowDeath[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 384;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.cow
                    != OpenSHC::Map::Units::States::USCW_BEING_SLAUGHTERED
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame == 2) {
                    DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_COW_MOO);
                }
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame == 10) {
                    DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_HORSE_FALL);
                }
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_GameState.playerDataArray[owner].availableCows -= 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
        } else if (state == OpenSHC::Map::Units::States::US_DISAPPEAR) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown += 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker += 1;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            }
        } else {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.cow = OpenSHC::Map::Units::States::USCW_GRAZING;
            DAT_UnitsState.makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
        }
    }

}
}
