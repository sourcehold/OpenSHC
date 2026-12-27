#include "../Units.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Map/Enums/MapOrientation.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/UnitsConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0053EEC0
    // FUNCTION: STRONGHOLDCRUSADER 0x0053EAA0
    void Units::UpdatePeasant()
    {
        int const owner = DAT_UnitsState.units[DAT_CurrentUnitSlotID].owner;
        int const campfire
            = DAT_GameState.playerDataArray[owner].buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_CAMPGROUND].id;
        DAT_GameState.playerDataArray[owner].availablePeasantsOrHousedPeasants++;
        DAT_UnitsState.clearHiddenFlagAndUpdatePosition(DAT_CurrentUnitSlotID);
        DAT_UnitsState.units[DAT_CurrentUnitSlotID].calculatedOwnerPlayerIndex
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].fixedRng & 7;
        OpenSHC::Map::Units::States::UnitState_PeasantShort const state
            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.peasant;
        if (state == OpenSHC::Map::Units::States::USP_CHOOSING_CAMPFIRE_SPOT) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 4;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].tribeID = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_GameState.playerDataArray[owner].availablePeasantsAtFire++;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 129;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                // appearing at the campfire
                DAT_GameState.playerDataArray[owner].unrecruitablePeasantCount++;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic
                    = OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType = -1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.peasant
                    = OpenSHC::Map::Units::States::USP_WALKING_TO_CAMPFIRE;
                return;
            }
            if (DAT_GameState.moveUnitAroundCampfire(
                    DAT_CurrentUnitSlotID, DAT_GameState.playerDataArray[owner].availablePeasantsOrHousedPeasants)
                == -1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
                return;
            }
            // called again, as the original does
            if (DAT_GameState.moveUnitAroundCampfire(
                    DAT_CurrentUnitSlotID, DAT_GameState.playerDataArray[owner].availablePeasantsOrHousedPeasants)
                > 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].idInTribe
                    = (short)DAT_GameState.playerDataArray[owner].availablePeasantsOrHousedPeasants;
                DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetX_2,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetY_2, 0);
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.peasant
                    = OpenSHC::Map::Units::States::USP_WALKING_TO_CAMPFIRE_SPOT;
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.peasant
                = OpenSHC::Map::Units::States::USP_WAITING_AT_CAMPFIRE;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = -1;
        } else if (state == OpenSHC::Map::Units::States::USP_WALKING_TO_CAMPFIRE) {
            // walking to the campfire
            DAT_GameState.playerDataArray[owner].unrecruitablePeasantCount++;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.peasant
                = OpenSHC::Map::Units::States::USP_SWEARING_LOYALTY;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
        } else if (state == OpenSHC::Map::Units::States::USP_SWEARING_LOYALTY) {
            // warming up at the campfire
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .peasantWarmingAtCampfire[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            DAT_GameState.playerDataArray[owner].unrecruitablePeasantCount++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitHasBecomeIdle = 1;
            } else {
                // one whole sprite store per orientation: the original keeps a full copy in each arm
                if (DAT_BuildingsState.buildings[campfire].orientation == OpenSHC::Map::Enums::MO_SOUTH) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8
                            / 2
                        + 341 + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 4;
                } else if (DAT_BuildingsState.buildings[campfire].orientation == OpenSHC::Map::Enums::MO_EAST) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 6) % 8
                            / 2
                        + 341 + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 4;
                } else if (DAT_BuildingsState.buildings[campfire].orientation == OpenSHC::Map::Enums::MO_WEST) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = (DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 2) % 8
                            / 2
                        + 341 + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 4;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected % 8 / 2
                        + 341 + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 4;
                }
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.peasant
                    = OpenSHC::Map::Units::States::USP_CHOOSING_CAMPFIRE_SPOT;
            }
        } else if (state == OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            // the last two arms store the same values: the original keeps them apart
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].moveInstructionSpeedDelayTracker
                    > OpenSHC::Map::Units::GMSD_STAND_STILL_ABOVE) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = -1;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].movementRunUpTime == 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            }
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.peasant
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.peasant;
        } else if (state == OpenSHC::Map::Units::States::US_UNKNOWN_108) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].stateBasedSpeed = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
        } else if (state == OpenSHC::Map::Units::States::US_FADE_IN_OR_OUT) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown
                += DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown < 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown >= 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 31;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.peasant
                == OpenSHC::Map::Units::States::USP_WALKING_TO_CAMPFIRE) {
                DAT_GameState.playerDataArray[owner].unrecruitablePeasantCount++;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType > 0
                && DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk != 0) {
                // turning into a military unit
                switch (DAT_UnitsState.units[DAT_CurrentUnitSlotID].unitTypeToChangeInto) {
                case OpenSHC::Map::Units::UT_TUNNELER:
                case OpenSHC::Map::Units::UT_E_ARCHER:
                case OpenSHC::Map::Units::UT_E_XBOW:
                case OpenSHC::Map::Units::UT_E_SPEAR:
                case OpenSHC::Map::Units::UT_E_PIKE:
                case OpenSHC::Map::Units::UT_E_MACE:
                case OpenSHC::Map::Units::UT_E_SWORD:
                case OpenSHC::Map::Units::UT_E_KNIGHT:
                case OpenSHC::Map::Units::UT_E_LADDER:
                case OpenSHC::Map::Units::UT_E_ENGINEER:
                case OpenSHC::Map::Units::UT_E_MONK:
                case OpenSHC::Map::Units::UT_S_CATAPULT:
                case OpenSHC::Map::Units::UT_S_TOWER:
                case OpenSHC::Map::Units::UT_S_BATTERINGRAM:
                case OpenSHC::Map::Units::UT_S_SHIELD:
                case OpenSHC::Map::Units::UT_S_BALLISTA:
                case OpenSHC::Map::Units::UT_A_ARCHER:
                case OpenSHC::Map::Units::UT_A_SLAVE:
                case OpenSHC::Map::Units::UT_A_SLINGER:
                case OpenSHC::Map::Units::UT_A_ASSASSIN:
                case OpenSHC::Map::Units::UT_A_HARCHER:
                case OpenSHC::Map::Units::UT_A_SWORDSMAN:
                case OpenSHC::Map::Units::UT_A_FIRETHROWER:
                case OpenSHC::Map::Units::UT_S_FBALLISTA:
                    DAT_GameState.playerDataArray[owner].pendingRecruitCount++;
                    break;
                }
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker <= 32) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.peasant
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].cachedState.peasant;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType < 0) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk == 0) {
                    return;
                }
                DAT_BuildingsState.prepareCampgroundCoords(owner);
                DAT_UnitsState.setDestinationForUnit(
                    DAT_CurrentUnitSlotID, DAT_BuildingsState.DAT_TempXOffset, DAT_BuildingsState.DAT_TempYOffset, 0);
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].engineerManningSiegeStateRef_checkType <= 0) {
                return;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].isDisappearingUnk == 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_TRANSITIONING;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
        } else if (state == OpenSHC::Map::Units::States::US_DISAPPEAR) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown > 32) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 32;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker++;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker <= 32) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
        } else if (state == OpenSHC::Map::Units::States::US_DEATH_01) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Short[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 416;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 392;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            }
        } else if (state == OpenSHC::Map::Units::States::US_DEATH_03) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Short[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 440;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 416;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            }
        } else if (DAT_UnitsState.isUnitInDeathState(DAT_CurrentUnitSlotID)) {
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                = DAT_UnitPropertiesDefinedData.animationFrames
                      .death24Short[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = 464;
                DAT_UnitHasBecomeIdle = 1;
            } else {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame + 440;
            }
            if (DAT_UnitHasBecomeIdle != 0) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
            }
        } else if (state == OpenSHC::Map::Units::States::USP_WALKING_TO_CAMPFIRE_SPOT) {
            // walking to a free place at the campfire
            DAT_BuildingsState.buildings[campfire].arrivingPeasantCount++;
            DAT_GameState.playerDataArray[owner].idlePeasantsCount++;
            DAT_GameState.playerDataArray[owner].availablePeasantsAtFire++;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSheetFrameOffset = 1;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 16;
            if (DAT_GameState.moveUnitAroundCampfire(
                    DAT_CurrentUnitSlotID, DAT_GameState.playerDataArray[owner].availablePeasantsOrHousedPeasants)
                == -1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
            }
            if (DAT_UnitsState.getDestination2EqualsGivenCoordinates(DAT_CurrentUnitSlotID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetX_2,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetY_2)) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].idInTribe
                    = (short)DAT_GameState.playerDataArray[owner].availablePeasantsOrHousedPeasants;
                DAT_UnitsState.setDestinationForUnit(DAT_CurrentUnitSlotID,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetX_2,
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetY_2, 0);
            }
            if (!DAT_UnitsState.hasUnitReachedDestination(DAT_CurrentUnitSlotID)) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.peasant
                = OpenSHC::Map::Units::States::USP_WAITING_AT_CAMPFIRE;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = -1;
        } else if (state == OpenSHC::Map::Units::States::USP_WAITING_AT_CAMPFIRE) {
            // idling at the campfire
            DAT_GameState.playerDataArray[owner].idlePeasantsCount++;
            DAT_GameState.playerDataArray[owner].availablePeasantsAtFire++;
            DAT_BuildingsState.buildings[campfire].seatedPeasantCount++;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirection
                = DAT_UnitsState.units[DAT_CurrentUnitSlotID].campfireFacingDirection;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationSpeed = 2;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].loopAnimationType = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == -1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 102;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 102) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .peasantCampfireStanding1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 129;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 125
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 4;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 103) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .peasantCampfireStanding2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 129;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 125
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 4;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 101) {
                // sitting down
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .peasantCampfireSitDown[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 173;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 1;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 125
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 4;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 100) {
                // standing up
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .peasantCampfireStandUp[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 129;
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 125
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 4;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 106) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .peasantCampfireSitting1[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 173;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 125
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 4;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 107) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .peasantCampfireSitting2[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 173;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 125
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 4;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 110) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .peasantCampfireSitting3[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 173;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 125
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 4;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 111) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 1;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .peasantCampfireSitting4[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 173;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 125
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 4;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 114) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .peasantCampfireStanding3[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 181;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 177
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 4;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 115) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .peasantCampfireStanding4[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 181;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 177
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 4;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 116) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .peasantCampfireStanding5[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 181;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 177
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 4;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 117) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .peasantCampfireStanding6[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 181;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 177
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 4;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 118) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
                int direction = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2;
                if ((DAT_UnitsState.units[DAT_CurrentUnitSlotID].fixedRng & 1) != 0) {
                    direction++;
                }
                if (direction >= 4) {
                    direction = 0;
                }
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .peasantCampfireStanding7[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = direction + 321;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = direction + 317 + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 4;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 119) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
                int const direction
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2;
                int nextDirection = direction + 1;
                if (nextDirection >= 4) {
                    nextDirection = 0;
                }
                if ((DAT_UnitsState.units[DAT_CurrentUnitSlotID].fixedRng & 1) != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = direction + 341;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber = nextDirection + 341;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 120) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated = 0;
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame
                    = DAT_UnitPropertiesDefinedData.animationFrames
                          .peasantCampfireStanding8[DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber];
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame <= 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 241;
                    DAT_UnitHasBecomeIdle = 1;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].gfxNumber
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected / 2 + 237
                        + DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationFrame * 4;
                }
            } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber > 16) {
                DAT_UnitHasBecomeIdle = 1;
            }
            if (DAT_UnitHasBecomeIdle == 0) {
                return;
            }
            // the animation has finished: choose the next one
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
            DAT_UnitHasBecomeIdle = 0;
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingUID
                != DAT_BuildingsState.buildings[campfire].uid) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.peasant
                    = OpenSHC::Map::Units::States::USP_CHOOSING_CAMPFIRE_SPOT;
            }
            if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].idInTribe
                != DAT_GameState.playerDataArray[owner].availablePeasantsOrHousedPeasants) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.peasant
                    = OpenSHC::Map::Units::States::USP_CHOOSING_CAMPFIRE_SPOT;
            }
            if (DAT_BuildingsState.buildings[campfire].campStage == 1) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 102;
            } else if (DAT_BuildingsState.buildings[campfire].campStage == 2) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated != 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 100;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate
                        // a ternary: the original picks the substate without a branch
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 102 ? 103 : 102;
                }
            } else if (DAT_BuildingsState.buildings[campfire].campStage == 4) {
                DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate
                    // a ternary: the original picks the substate without a branch
                    = DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated != 0 ? 100 : 120;
            } else if (DAT_BuildingsState.buildings[campfire].campStage == 3) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated == 0) {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 101;
                } else {
                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate
                        // a ternary: the original picks the substate without a branch
                        = DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 106 ? 107 : 106;
                }
            } else if (DAT_BuildingsState.buildings[campfire].campStage == 5
                || DAT_BuildingsState.buildings[campfire].campStage == 6) {
                if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].peasantAlwaysZero != 0) {
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated != 0) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 100;
                    } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 114) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 115;
                    } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 115) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 116;
                    } else {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate
                            // a ternary: the original picks the substate without a branch
                            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate != 116 ? 114 : 117;
                    }
                } else {
                    if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].seated == 0) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 101;
                    } else if (DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate == 106) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate = 110;
                    } else {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate
                            // a ternary: the original picks the substate without a branch
                            = DAT_UnitsState.units[DAT_CurrentUnitSlotID].substate != 110 ? 106 : 111;
                    }
                }
            }
            if (DAT_TileMapState.PathConnectionLayer[DAT_UnitsState.units[DAT_CurrentUnitSlotID].tile] != 0) {
                return;
            }
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
            DAT_UnitsState.units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
        }
    }

}
}
