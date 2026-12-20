#include "../UnitsState.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/DE/SHCDE/eSFX.hpp"
#include "OpenSHC/Map/Buildings/BuildingLogicalState.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/LogicHelpers/Logic1.hpp"
#include "OpenSHC/Map/TileMapStateConstants.hpp"
#include "OpenSHC/Map/Units/Pathfinding/DestinationNeededEnum.hpp"
#include "OpenSHC/Map/Units/States/UnitState.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"
#include "OpenSHC/Map/Units/UnitsStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_BuildingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_CurrentUnitSlotID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitHasBecomeIdle.hpp"
#include "OpenSHC/Globals/DAT_UnitPropertiesDefinedData.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_UpdateUnitsTracker.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using OpenSHC::Map::Units::UnitLogicState;
        using OpenSHC::Map::Units::UnitType;
        using OpenSHC::Map::Units::States::UnitState;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00579720
        // FUNCTION: STRONGHOLDCRUSADER 0x00579300
        void UnitsState::updateUnits()

        {
            /* the 16th of the units checked for being stuck this tick */
            int const _checkedSlotRemainder = SEC_RNG.currentNumber2 % 16;
            DAT_LowLevelMemory.fillMemory_ByteValue(
                sizeof(DAT_TileMapState.OccupancyLayer), 0, DAT_TileMapState.OccupancyLayer);
            DAT_GameState.playerDataArray[0].healerCount = 0;
            DAT_GameState.playerDataArray[1].healerCount = 0;
            DAT_GameState.playerDataArray[2].healerCount = 0;
            DAT_GameState.playerDataArray[3].healerCount = 0;
            DAT_GameState.playerDataArray[4].healerCount = 0;
            DAT_GameState.playerDataArray[5].healerCount = 0;
            DAT_GameState.playerDataArray[6].healerCount = 0;
            DAT_GameState.playerDataArray[7].healerCount = 0;
            DAT_GameState.playerDataArray[8].healerCount = 0;
            this->unitCount = 0;
            this->maxUnitCount = 0;
            for (DAT_CurrentUnitSlotID = 1; DAT_CurrentUnitSlotID < OPENSHC_MAX_UNITS; ++DAT_CurrentUnitSlotID) {
                if (this->units[DAT_CurrentUnitSlotID].logicalState == OpenSHC::Map::Units::ULS_INVISIBLE) {
                    continue;
                }
                this->maxUnitCount = DAT_CurrentUnitSlotID + 1;
                this->units[DAT_CurrentUnitSlotID].isShotTarget = 0;
                this->units[DAT_CurrentUnitSlotID].attackedBy = 0;
                this->units[DAT_CurrentUnitSlotID].huntedBy = 0;
                this->units[DAT_CurrentUnitSlotID].shooterCount = 0;
                this->units[DAT_CurrentUnitSlotID].renderBatchMode = 0;
                /*
                  This literally does nothing, this variable is not used elsewhere, what the
                   hell?
                 */

                if (this->units[DAT_CurrentUnitSlotID].targetedCountdown != 0) {
                    --this->units[DAT_CurrentUnitSlotID].targetedCountdown;
                }
                if (this->units[DAT_CurrentUnitSlotID].state.generic
                        == OpenSHC::Map::Units::States::US_DETERMINE_NEXT_STATE
                    && !this->isUnitRegisteredOnItsOwnTile(DAT_CurrentUnitSlotID)) {
                    ++this->lostChimps;
                    this->units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_REMOVE;
                }
                int const _owner = this->units[DAT_CurrentUnitSlotID].owner;
                if (DAT_GameSynchronyState.currentPlayerFullIDArray[_owner] != -1) {
                    this->units[DAT_CurrentUnitSlotID].siegeTargetPlayerID = 0;
                } else {
                    this->units[DAT_CurrentUnitSlotID].siegeTargetPlayerID
                        = DAT_GameState.playerDataArray[_owner].attackedPlayerID;
                }
                if (this->units[DAT_CurrentUnitSlotID].blessedAmount != 0) {
                    --this->units[DAT_CurrentUnitSlotID].blessedAmount;
                    ++DAT_GameState.playerDataArray[_owner].blessedPeopleCount;
                } else if (DAT_UnitPropertiesDefinedData.NotBlessableUnits[this->units[DAT_CurrentUnitSlotID].unitType]
                    == 0) {
                    ++DAT_GameState.playerDataArray[_owner].unblessedPeopleCount;
                }
                // every 16th unit per tick is checked for being stuck somewhere it cannot be
                if (DAT_CurrentUnitSlotID % 16 == _checkedSlotRemainder) {
                    int const _unitTile = this->units[DAT_CurrentUnitSlotID].tile;
                    if (DAT_TileMapState.PathConnectionLayer[_unitTile] == 0
                        && (DAT_TileMapState.LogicLayer[_unitTile] & LogicHelpers::L_MOAT) == 0
                        && this->units[DAT_CurrentUnitSlotID].moveRelatedFlag != 1) {
                        short const _tileBuildingID = DAT_TileMapState.BuildingLayer[_unitTile];
                        if ((_tileBuildingID == 0
                                || (DAT_BuildingsState.buildings[_tileBuildingID].logicalState
                                        == OpenSHC::Map::Buildings::BLS_NORMAL
                                    && DAT_BuildingDefinedData.BuildingIsGateHouseArray
                                            [(short)DAT_BuildingsState.buildings[_tileBuildingID].buildingType]
                                        == 0
                                    && DAT_BuildingsState.buildings[_tileBuildingID].buildingType
                                        != OpenSHC::Map::Buildings::BT_DRAWBRIDGE))
                            && this->units[DAT_CurrentUnitSlotID].state.generic
                                != OpenSHC::Map::Units::States::US_DISAPPEAR) {
                            if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_CHICKEN) {
                                DAT_SFXState.playSFXAtLocation(DAT_UnitsState.units[DAT_CurrentUnitSlotID].x,
                                    DAT_UnitsState.units[DAT_CurrentUnitSlotID].y, OpenSHC::DE::SHCDE::FX_CHICKEN_FLAP);
                            }
                            if ((int)(DAT_GameCore.mapTimeInTicks - this->units[DAT_CurrentUnitSlotID].time)
                                    >= STUR_MIN_AGE_TICKS
                                && this->units[DAT_CurrentUnitSlotID].unitType != OpenSHC::Map::Units::UT_S_TOWER) {
                                if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_LORD) {
                                    int const _targetY = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetY_2;
                                    int const _targetX = DAT_UnitsState.units[DAT_CurrentUnitSlotID].targetX_2;
                                    this->setPositionOfUnit(DAT_CurrentUnitSlotID, _targetX, _targetY,
                                        DAT_TileMapState
                                            .HeightLayer[DAT_ViewportRenderState.translationMatrix[_targetY].addXgetTile
                                                + _targetX]);
                                    this->units[DAT_CurrentUnitSlotID].state.lord
                                        = OpenSHC::Map::Units::States::USLO_RETURNING_TO_KEEP;
                                    this->units[DAT_CurrentUnitSlotID].destinationNeeded
                                        = OpenSHC::Map::Units::Pathfinding::DNE_DESTINATION_HAS_BEEN_SET;
                                } else {
                                    this->units[DAT_CurrentUnitSlotID].state.generic
                                        = OpenSHC::Map::Units::States::US_DISAPPEAR;
                                    this->units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                                }
                            }
                        }
                    }
                    if ((this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_CATAPULT
                            || this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_S_FBALLISTA)
                        && (DAT_TileMapState.LogicLayer[this->units[DAT_CurrentUnitSlotID].tile]
                               & (LogicHelpers::L_KEEP_NON_MANOR_HOUSE | LogicHelpers::L_MOAT))
                            != 0) {
                        this->units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
                        this->units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                    }
                }
                if (this->units[DAT_CurrentUnitSlotID].logicalState == OpenSHC::Map::Units::ULS_NORMAL
                    && (this->units[DAT_CurrentUnitSlotID].x == 0 || this->units[DAT_CurrentUnitSlotID].y == 0
                        || this->units[DAT_CurrentUnitSlotID].tile < 0)) {
                    this->units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DISAPPEAR;
                    this->units[DAT_CurrentUnitSlotID].updateTickTracker = 0;
                }
            }
            for (DAT_CurrentUnitSlotID = 1; DAT_CurrentUnitSlotID < this->maxUnitCount; ++DAT_CurrentUnitSlotID) {
                if (this->units[DAT_CurrentUnitSlotID].logicalState == OpenSHC::Map::Units::ULS_INVISIBLE) {
                    continue;
                }
                if (this->units[DAT_CurrentUnitSlotID].state.generic == OpenSHC::Map::Units::States::US_MELEE_ATTACK) {
                    int const _attackedUnitID = this->units[DAT_CurrentUnitSlotID].attackedUnitID;
                    ++this->units[_attackedUnitID].attackedBy;
                    if (this->units[_attackedUnitID].attackedUnitID != DAT_CurrentUnitSlotID) {
                        ++this->units[DAT_CurrentUnitSlotID].attackedBy;
                    }
                    if (this->units[_attackedUnitID].attackedBy == 1 && this->units[_attackedUnitID].isStalked == 0) {
                        ++DAT_GameCore.battleIntensityAccumulator;
                    }
                }
                short const _huntedUnitID = this->units[DAT_CurrentUnitSlotID].chasedEnemyUnitID;
                if (_huntedUnitID != 0) {
                    ++this->units[_huntedUnitID].huntedBy;
                }
                short const _unknownUnitID = this->units[DAT_CurrentUnitSlotID].aimedAtUnitID;
                if (_unknownUnitID != 0) {
                    ++this->units[_unknownUnitID].shooterCount;
                }
                if (this->units[DAT_CurrentUnitSlotID].underFireCounter > 0) {
                    --this->units[DAT_CurrentUnitSlotID].underFireCounter;
                }
            }
            uint _tick0To64 = DAT_GameCore.mapTimeInTicks & 0x3f;
            for (int _playerID = 1; _playerID < 9; ++_playerID) {
                DAT_GameState.playerDataArray[_playerID].totalTroopsType0 = 0;
                DAT_GameState.playerDataArray[_playerID].idlePeasantsCount = 0;
                DAT_GameState.playerDataArray[_playerID].totalDefensiveTroops = 0;
                DAT_GameState.playerDataArray[_playerID].totalRaidingTroops = 0;
                DAT_GameState.playerDataArray[_playerID].totalAttackTroops = 0;
                DAT_GameState.playerDataArray[_playerID].totalSortieRangedTroops = 0;
                DAT_GameState.playerDataArray[_playerID].totalSortieMeleeTroops = 0;
                DAT_GameState.playerDataArray[_playerID].engineerCount = 0;
                DAT_GameState.playerDataArray[_playerID].idleEngineerCount = 0;
                DAT_GameState.playerDataArray[_playerID].totalAttackingEngineerTroops = 0;
                DAT_GameState.playerDataArray[_playerID].harassingSiegeEngineerCount = 0;
                DAT_GameState.playerDataArray[_playerID].totalDiggingUnitTroops = 0;
                DAT_GameState.playerDataArray[_playerID].totalAssassinTroops = 0;
                DAT_GameState.playerDataArray[_playerID].totalUnit2Troops = 0;
                DAT_GameState.playerDataArray[_playerID].totalLaddermenTroops = 0;
                DAT_GameState.playerDataArray[_playerID].totalTunnelerTroops = 0;
                DAT_GameState.playerDataArray[_playerID].totalUnitPatrolTroops = 0;
                DAT_GameState.playerDataArray[_playerID].totalUnitBackupTroops = 0;
                DAT_GameState.playerDataArray[_playerID].totalUnitEngageTroops = 0;
                DAT_GameState.playerDataArray[_playerID].totalUnitSiegeDefTroops = 0;
                DAT_GameState.playerDataArray[_playerID].totalMaxDefaultTroops = 0;
                DAT_GameState.playerDataArray[_playerID].harassingSiegeEnginesCount = 0;
                if (_tick0To64 == 0) {
                    DAT_GameState.playerDataArray[_playerID].totalTroopValue = 0;
                }
            }
            for (DAT_CurrentUnitSlotID = 1; DAT_CurrentUnitSlotID < this->maxUnitCount; ++DAT_CurrentUnitSlotID) {
                if (this->units[DAT_CurrentUnitSlotID].logicalState == OpenSHC::Map::Units::ULS_INVISIBLE) {
                    continue;
                }
                ++this->unitCount;
                if (this->units[DAT_CurrentUnitSlotID].isLargeUnit != 0) {
                    this->stampOccupancyFlagOnSurroundingTiles(DAT_CurrentUnitSlotID);
                }
                DAT_TileMapState.OccupancyLayer[this->units[DAT_CurrentUnitSlotID].tile]
                    |= this->units[DAT_CurrentUnitSlotID].occupancyOrFlag;
                if (this->units[DAT_CurrentUnitSlotID].isSelectable_OR_matchTime != 0) {
                    int const _ownerID = this->units[DAT_CurrentUnitSlotID].owner;
                    if ((DAT_GameCore.mapTimeInTicks & 0x3f) == 0) {
                        DAT_GameState.playerDataArray[_ownerID].totalTroopValue
                            += DAT_TroopValueState.getValueOfTroopType(
                                (UnitType)(short)this->units[DAT_CurrentUnitSlotID].unitType);
                        if (this->units[DAT_CurrentUnitSlotID].firstNameIndex <= 0) {
                            /*
                              Every 0x3f ticks, assign names to citizen units
                             */

                            this->assignNameToUnit(DAT_CurrentUnitSlotID);
                        }
                    }
                    if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_A_HARCHER) {
                        DAT_TileMapState.SEC_TileMap1104[this->units[DAT_CurrentUnitSlotID].tile] = 6;
                    } else if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_A_FIRETHROWER) {
                        this->writeSixToTileMap1104InAllDirections(DAT_CurrentUnitSlotID, 6);
                    }
                    if (this->units[DAT_CurrentUnitSlotID].unitType != OpenSHC::Map::Units::UT_LORD) {
                        short _aiBehaviour = this->units[DAT_CurrentUnitSlotID].aiUnitBehaviourType;
                        if (_aiBehaviour == 10) {
                            ++DAT_GameState.playerDataArray[_ownerID].totalAttackingEngineerTroops;
                            ++DAT_GameState.playerDataArray[_ownerID].totalAttackTroops;
                        } else if (this->units[DAT_CurrentUnitSlotID].unitType != OpenSHC::Map::Units::UT_E_ENGINEER) {
                            /*
                              fixme: TODO, review this bit, cannot be true!
                             */

                            switch (_aiBehaviour) {
                            case 0:
                                ++DAT_GameState.playerDataArray[_ownerID].totalTroopsType0;
                                break;
                            case 1:
                            case 4:
                                ++DAT_GameState.playerDataArray[_ownerID].totalDefensiveTroops;
                                break;
                            case 2:
                                ++DAT_GameState.playerDataArray[_ownerID].totalRaidingTroops;
                                break;
                            default:
                                break;
                            case 6:
                                ++DAT_GameState.playerDataArray[_ownerID].totalSortieRangedTroops;
                                break;
                            case 7:
                                ++DAT_GameState.playerDataArray[_ownerID].totalSortieMeleeTroops;
                                break;
                            case 11:
                                ++DAT_GameState.playerDataArray[_ownerID].totalDiggingUnitTroops;
                                ++DAT_GameState.playerDataArray[_ownerID].totalAttackTroops;
                                break;
                            case 12:
                                ++DAT_GameState.playerDataArray[_ownerID].totalAssassinTroops;
                                ++DAT_GameState.playerDataArray[_ownerID].totalAttackTroops;
                                break;
                            case 13:
                                ++DAT_GameState.playerDataArray[_ownerID].totalUnit2Troops;
                                ++DAT_GameState.playerDataArray[_ownerID].totalAttackTroops;
                                break;
                            case 14:
                                ++DAT_GameState.playerDataArray[_ownerID].totalLaddermenTroops;
                                ++DAT_GameState.playerDataArray[_ownerID].totalAttackTroops;
                                break;
                            case 15:
                                ++DAT_GameState.playerDataArray[_ownerID].totalTunnelerTroops;
                                ++DAT_GameState.playerDataArray[_ownerID].totalAttackTroops;
                                break;
                            case 16:
                                ++DAT_GameState.playerDataArray[_ownerID].totalUnitPatrolTroops;
                                ++DAT_GameState.playerDataArray[_ownerID].totalAttackTroops;
                                break;
                            case 17:
                                ++DAT_GameState.playerDataArray[_ownerID].totalUnitBackupTroops;
                                ++DAT_GameState.playerDataArray[_ownerID].totalAttackTroops;
                                break;
                            case 18:
                                ++DAT_GameState.playerDataArray[_ownerID].totalUnitEngageTroops;
                                ++DAT_GameState.playerDataArray[_ownerID].totalAttackTroops;
                                break;
                            case 19:
                                ++DAT_GameState.playerDataArray[_ownerID].totalUnitSiegeDefTroops;
                                ++DAT_GameState.playerDataArray[_ownerID].totalAttackTroops;
                                break;
                            case 20:
                                ++DAT_GameState.playerDataArray[_ownerID].totalMaxDefaultTroops;
                                ++DAT_GameState.playerDataArray[_ownerID].totalAttackTroops;
                                break;
                            case 21:
                                ++DAT_GameState.playerDataArray[_ownerID].harassingSiegeEnginesCount;
                            }
                        }
                    }
                }
                if ((this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_E_ARCHER
                        || this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_A_ARCHER)
                    // the arabian archer's USAA_AIMING and USAA_SHOOTING have the same values
                    && (this->units[DAT_CurrentUnitSlotID].state.crusaderArcher
                            == OpenSHC::Map::Units::States::USCA_AIMING
                        || this->units[DAT_CurrentUnitSlotID].state.crusaderArcher
                            == OpenSHC::Map::Units::States::USCA_SHOOTING)) {
                    int const _targetID = this->units[DAT_CurrentUnitSlotID].shootTargetedUnit;
                    if (_targetID > 0 && this->units[_targetID].uid == this->units[DAT_CurrentUnitSlotID].targetUID) {
                        this->units[_targetID].isShotTarget = 1;
                    }
                }
                if (this->units[DAT_CurrentUnitSlotID].enemyNoticeFrequencyMask != 0) {
                    // the mask and the random value through a pointer (read like the test above, they lose the match)
                    Unit* const _unit = &this->units[DAT_CurrentUnitSlotID];
                    int const _noticeFrequency = _unit->enemyNoticeFrequencyMask;
                    if ((DAT_GameState.mapAndTime.totalGameTicks & _noticeFrequency)
                        == (_unit->fixedRng & _noticeFrequency)) {
                        if (this->units[DAT_CurrentUnitSlotID].owner == 0) {
                            this->units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance
                                = this->computeDistanceToNearestEnemyForLegacyMissions(DAT_CurrentUnitSlotID);
                        } else {
                            dword _closestEnemyDistance = this->findNearestEnemyAndHeadTowardsIt(DAT_CurrentUnitSlotID);
                            this->units[DAT_CurrentUnitSlotID].closestEnemyMicroDistance = _closestEnemyDistance;
                            this->units[DAT_CurrentUnitSlotID].assassinNearestEnemyMicroDistance
                                = this->assassinNearestEnemyDistance;
                        }
                    }
                }
                short* const _lookForEnemy = &this->units[DAT_CurrentUnitSlotID].lookForEnemy;
                if (this->units[DAT_CurrentUnitSlotID].lookForEnemy < 0) {
                    (*_lookForEnemy)++;
                } else {
                    *_lookForEnemy = 0;
                }
                short* const _movementCooldown = &this->units[DAT_CurrentUnitSlotID].movementCooldown;
                if (this->units[DAT_CurrentUnitSlotID].movementCooldown < 0) {
                    (*_movementCooldown)++;
                }
                this->units[DAT_CurrentUnitSlotID].SA = 0;
                if (DAT_TileMapState.isViewFullyRaised != 0) {
                    byte _heightDiv10 = this->units[DAT_CurrentUnitSlotID].heightDiv10;
                    if (_heightDiv10 != 0) {
                        this->units[DAT_CurrentUnitSlotID].loweredViewHeightOffset
                            -= DAT_UnitPropertiesDefinedData.field_0x11a24[DAT_UpdateUnitsTracker - _heightDiv10];
                        if (this->units[DAT_CurrentUnitSlotID].loweredViewHeightOffset > 100) {
                            this->units[DAT_CurrentUnitSlotID].loweredViewHeightOffset = 0;
                        }
                        if ((int)DAT_UpdateUnitsTracker >= this->units[DAT_CurrentUnitSlotID].heightDiv10 + 13) {
                            this->units[DAT_CurrentUnitSlotID].heightDiv10 = 0;
                            this->units[DAT_CurrentUnitSlotID].loweredViewHeightOffset = 0;
                        }
                    }
                }
            }
            DAT_EntityState.recountActiveFires();
            DAT_EntityState.flagUnitsWithActiveEntity();
            for (DAT_CurrentUnitSlotID = 1; DAT_CurrentUnitSlotID < this->maxUnitCount; ++DAT_CurrentUnitSlotID) {
                switch (this->units[DAT_CurrentUnitSlotID].logicalState) {
                case OpenSHC::Map::Units::ULS_INVISIBLE:
                    continue;
                case (UnitLogicState)5:
                    this->units[DAT_CurrentUnitSlotID].logicalState = (UnitLogicState)1;
                    continue;
                case (UnitLogicState)1:
                    this->units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_NORMAL;
                    break;
                case OpenSHC::Map::Units::ULS_REMOVE:
                    this->deleteUnit(DAT_CurrentUnitSlotID);
                    continue;
                case OpenSHC::Map::Units::ULS_TRANSITIONING:
                    this->changeUnitType(DAT_CurrentUnitSlotID);
                    break;
                }
                ++this->units[DAT_CurrentUnitSlotID].animationTicker;
                if (this->units[DAT_CurrentUnitSlotID].animationTicker
                    > this->units[DAT_CurrentUnitSlotID].animationSpeed
                        + this->units[DAT_CurrentUnitSlotID].animationLeapTicksTotal) {
                    this->units[DAT_CurrentUnitSlotID].animationLeapTicksTotal
                        = this->units[DAT_CurrentUnitSlotID].animationTicker;
                    ++this->units[DAT_CurrentUnitSlotID].animationCycleNumber;
                    this->units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented = TRUE;
                    if (this->units[DAT_CurrentUnitSlotID].animationCycleNumber >= 1000) {
                        DAT_UnitsState.units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    }
                } else {
                    this->units[DAT_CurrentUnitSlotID].animationCycleNumberHasJustIncremented = FALSE;
                }
                if (this->units[DAT_CurrentUnitSlotID].faceViewer != 0) {
                    this->units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected
                        = DAT_TileMapState.screenSouthEastDirection - DAT_TileMapState.mapOrientation;
                } else if (this->units[DAT_CurrentUnitSlotID].state.generic
                    == OpenSHC::Map::Units::States::US_MELEE_ATTACK) {
                    this->units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected
                        = this->units[DAT_CurrentUnitSlotID].orientation - DAT_TileMapState.mapOrientation;
                } else {
                    this->units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected
                        = this->units[DAT_CurrentUnitSlotID].facingDirection - DAT_TileMapState.mapOrientation;
                }
                if (this->units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected < 0) {
                    this->units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected += 8;
                }
                int const _ownerID = this->units[DAT_CurrentUnitSlotID].owner;
                ++DAT_GameState.playerDataArray[_ownerID].countEntities;
                if (DAT_UnitPropertiesDefinedData.COMPUTER_MANAGED[this->units[DAT_CurrentUnitSlotID].unitType] != 0) {
                    ++DAT_GameState.playerDataArray[_ownerID].currentPopulation_2;
                }
                DAT_UnitHasBecomeIdle = 0;
                if (this->units[DAT_CurrentUnitSlotID].dying != 0
                    && this->units[DAT_CurrentUnitSlotID].state.generic != OpenSHC::Map::Units::States::US_DISAPPEAR) {
                    UnitTypeShort const _dyingType = this->units[DAT_CurrentUnitSlotID].unitType;
                    if (_dyingType != OpenSHC::Map::Units::UT_BURNINGMAN
                        && _dyingType != OpenSHC::Map::Units::UT_BURNING_ANIMAL_BIG
                        && _dyingType != OpenSHC::Map::Units::UT_BURNING_ANIMAL_SMALL
                        && (this->units[DAT_CurrentUnitSlotID].state.generic < OpenSHC::Map::Units::States::US_DEATH_01
                            || this->units[DAT_CurrentUnitSlotID].state.generic
                                > OpenSHC::Map::Units::States::US_CORPSE)) {
                        this->units[DAT_CurrentUnitSlotID].state.generic = OpenSHC::Map::Units::States::US_DEATH_01;
                        this->units[DAT_CurrentUnitSlotID].animationCycleNumber = 0;
                    }
                }
                if (DAT_UnitPropertiesDefinedData.COMPUTER_CONTROLLED[this->units[DAT_CurrentUnitSlotID].unitType]
                    != 0) {
                    int const _workplaceID = DAT_UnitsState.units[DAT_CurrentUnitSlotID].workplaceBuildingID_1;
                    if (DAT_BuildingsState.buildings[_workplaceID].uid
                        != this->units[DAT_CurrentUnitSlotID].workplaceBuildingUID) {
                        this->makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
                        if (this->units[DAT_CurrentUnitSlotID].stepProgress >= 8) {
                            this->units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_TRANSITIONING;
                            this->units[DAT_CurrentUnitSlotID].unitTypeToChangeInto = OpenSHC::Map::Units::UT_PEASANT;
                            this->units[DAT_CurrentUnitSlotID].stateAfterTypeChange.peasant
                                = OpenSHC::Map::Units::States::USP_CHOOSING_CAMPFIRE_SPOT;
                            this->units[DAT_CurrentUnitSlotID].workplaceBuildingID_1 = 0;
                            this->clearHiddenFlagAndUpdatePosition(DAT_CurrentUnitSlotID);
                        }
                    } else if (DAT_BuildingsState.buildings[_workplaceID].sleeping != false) {
                        this->makeUnitStopWalkingByClearingPathProgressState(DAT_CurrentUnitSlotID);
                        if (this->units[DAT_CurrentUnitSlotID].stepProgress >= 8) {
                            this->units[DAT_CurrentUnitSlotID].logicalState = OpenSHC::Map::Units::ULS_TRANSITIONING;
                            this->units[DAT_CurrentUnitSlotID].unitTypeToChangeInto = OpenSHC::Map::Units::UT_PEASANT;
                            this->units[DAT_CurrentUnitSlotID].stateAfterTypeChange.peasant
                                = OpenSHC::Map::Units::States::USP_CHOOSING_CAMPFIRE_SPOT;
                            this->units[DAT_CurrentUnitSlotID].workplaceBuildingID_1 = 0;
                            this->clearHiddenFlagAndUpdatePosition(DAT_CurrentUnitSlotID);
                        }
                        this->units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                    }
                }
                this->units[DAT_CurrentUnitSlotID].idleActivityType = 0;
                this->processMeleeInitiation(DAT_CurrentUnitSlotID);
                this->units[DAT_CurrentUnitSlotID].stateBeforeUpdate = this->units[DAT_CurrentUnitSlotID].state.generic;
                if (this->units[DAT_CurrentUnitSlotID].logicalState != OpenSHC::Map::Units::ULS_TRANSITIONING) {
                    /*
                      Update unit state
                     */

                    (*DAT_UnitPropertiesDefinedData.UpdateUnitFunctions[this->units[DAT_CurrentUnitSlotID].unitType])();
                }
                UnitStateShort const _previousState = this->units[DAT_CurrentUnitSlotID].stateBeforeUpdate;
                // a digger that just left one of its two digging states (0x7c has no name yet)
                if (_previousState != this->units[DAT_CurrentUnitSlotID].state.generic
                    && (_previousState == OpenSHC::Map::Units::States::US_DIG_MOAT
                        || _previousState == OpenSHC::Map::Units::States::US_FILL_MOAT)) {
                    int const _digTile = this->units[DAT_CurrentUnitSlotID].digTileTarget;
                    if (DAT_TileMapState.moats[_digTile].owner != 0) {
                        DAT_TileMapState.moats[_digTile].diggerCrowding -= MDIG_CROWDING_PER_DIGGER;
                    }
                }
                this->units[DAT_CurrentUnitSlotID].climbDrawXOffset = 0;
                if (this->units[DAT_CurrentUnitSlotID].usingTeleport != 0) {
                    /*
                      Climbing
                     */

                    this->unitClimbing(DAT_CurrentUnitSlotID);
                } else {
                    int* const _moveTicker = &this->units[DAT_CurrentUnitSlotID].moveTickCounter;
                    /*
                      Not climbing
                     */

                    (*_moveTicker)++;
                    int const _moveTicks = this->units[DAT_CurrentUnitSlotID].moveTickCounter;
                    if (_moveTicks - this->units[DAT_CurrentUnitSlotID].lastMoveTick
                        > this->units[DAT_CurrentUnitSlotID].calculatedMovementSpeed
                            + this->units[DAT_CurrentUnitSlotID].stateBasedSpeed
                            + this->units[DAT_CurrentUnitSlotID].moveDelay) {
                        this->units[DAT_CurrentUnitSlotID].lastMoveTick = _moveTicks;
                        short* const _movementRunUpTime = &this->units[DAT_CurrentUnitSlotID].movementRunUpTime;
                        if (this->units[DAT_CurrentUnitSlotID].movementRunUpTime > 0) {
                            (*_movementRunUpTime)--;
                        } else {
                            *_movementRunUpTime = 0;
                        }
                        if (this->processUnitMove(
                                DAT_CurrentUnitSlotID, this->units[DAT_CurrentUnitSlotID].stateBasedSpeed)
                            != 0) {
                            if (this->units[DAT_CurrentUnitSlotID].state.generic
                                    == OpenSHC::Map::Units::States::US_MOVE_TO_DESTINATION
                                && this->units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown != 0
                                && this->units[DAT_CurrentUnitSlotID].fadeType == 0) {
                                this->units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown = 0;
                            }
                            // match-driven: the step in two identical arms, merged again by MSVC after register
                            // allocation. The original reads a second field of the unit here: it leaves the unit's
                            // address behind (a dead lea) where the steps below leave the counter's address. A test of
                            // any field of the unit gives that code, so which one it was is not known.
                            if (this->units[DAT_CurrentUnitSlotID].stateBasedSpeed != 0) {
                                ++this->units[DAT_CurrentUnitSlotID].loopFrame16;
                            } else {
                                ++this->units[DAT_CurrentUnitSlotID].loopFrame16;
                            }
                            if (this->units[DAT_CurrentUnitSlotID].loopFrame16 >= 16) {
                                this->units[DAT_CurrentUnitSlotID].loopFrame16 = 0;
                            }
                            this->units[DAT_CurrentUnitSlotID].loopFrame14Step2 += 2;
                            if (this->units[DAT_CurrentUnitSlotID].loopFrame14Step2 >= 14) {
                                this->units[DAT_CurrentUnitSlotID].loopFrame14Step2 = 0;
                            }
                            this->units[DAT_CurrentUnitSlotID].loopFrame16Step2 += 2;
                            if (this->units[DAT_CurrentUnitSlotID].loopFrame16Step2 >= 16) {
                                this->units[DAT_CurrentUnitSlotID].loopFrame16Step2 = 0;
                            }
                            ++this->units[DAT_CurrentUnitSlotID].loopFrame18;
                            if (this->units[DAT_CurrentUnitSlotID].loopFrame18 >= 18) {
                                this->units[DAT_CurrentUnitSlotID].loopFrame18 = 0;
                            }
                            ++this->units[DAT_CurrentUnitSlotID].loopFrame24;
                            if (this->units[DAT_CurrentUnitSlotID].loopFrame24 >= 24) {
                                this->units[DAT_CurrentUnitSlotID].loopFrame24 = 0;
                            }
                        }
                        ++this->units[DAT_CurrentUnitSlotID].loopFrame12;
                        if (this->units[DAT_CurrentUnitSlotID].loopFrame12 >= 12) {
                            this->units[DAT_CurrentUnitSlotID].loopFrame12 = 0;
                        }
                        this->calculateUnitMovementSpeed(DAT_CurrentUnitSlotID);
                    }
                }
                this->recomputeUnitStandingHeight(DAT_CurrentUnitSlotID);
                switch (this->units[DAT_CurrentUnitSlotID].loopAnimationType) {
                case 16:
                    this->units[DAT_CurrentUnitSlotID].gfxNumber
                        = this->units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected
                        + this->units[DAT_CurrentUnitSlotID].animationSheetFrameOffset;
                    this->units[DAT_CurrentUnitSlotID].gfxNumber += this->units[DAT_CurrentUnitSlotID].loopFrame16 * 8;
                    if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_A_HARCHER) {
                        this->units[DAT_CurrentUnitSlotID].overlayImageID
                            = this->units[DAT_CurrentUnitSlotID].gfxNumber;
                    }
                    if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_E_KNIGHT) {
                        this->units[DAT_CurrentUnitSlotID].overlayImageID
                            = this->units[DAT_CurrentUnitSlotID].gfxNumber;
                        if ((DAT_CurrentUnitSlotID & 1) != 0) {
                            this->units[DAT_CurrentUnitSlotID].overlayImageID += 624;
                        } else if (this->units[DAT_CurrentUnitSlotID].stateBasedSpeed != 0
                            && (this->units[DAT_CurrentUnitSlotID].chasedEnemyUnitID != 0
                                || this->units[DAT_CurrentUnitSlotID].targetingType
                                    == OpenSHC::Map::Units::UIT_UNIT_ATTACK_UNIT)
                            && this->units[DAT_CurrentUnitSlotID].currentIndexInPathPlan
                                >= this->units[DAT_CurrentUnitSlotID].totalSizeOfPathPlan - 16) {
                            /* a charging knight */
                            this->units[DAT_CurrentUnitSlotID].overlayImageID += 128;
                        }
                    }
                    break;
                case 14:
                    this->units[DAT_CurrentUnitSlotID].gfxNumber
                        = this->units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected
                        + this->units[DAT_CurrentUnitSlotID].animationSheetFrameOffset;
                    this->units[DAT_CurrentUnitSlotID].gfxNumber
                        += this->units[DAT_CurrentUnitSlotID].loopFrame14Step2 * 8;
                    break;
                case 18:
                    this->units[DAT_CurrentUnitSlotID].gfxNumber
                        = this->units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected
                        + this->units[DAT_CurrentUnitSlotID].animationSheetFrameOffset;
                    this->units[DAT_CurrentUnitSlotID].gfxNumber += this->units[DAT_CurrentUnitSlotID].loopFrame18 * 8;
                    break;
                case 24:
                    this->units[DAT_CurrentUnitSlotID].gfxNumber
                        = this->units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected
                        + this->units[DAT_CurrentUnitSlotID].animationSheetFrameOffset;
                    this->units[DAT_CurrentUnitSlotID].gfxNumber += this->units[DAT_CurrentUnitSlotID].loopFrame24 * 8;
                    break;
                case 8:
                    this->units[DAT_CurrentUnitSlotID].gfxNumber
                        = this->units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected
                        + this->units[DAT_CurrentUnitSlotID].animationSheetFrameOffset;
                    this->units[DAT_CurrentUnitSlotID].gfxNumber
                        += this->units[DAT_CurrentUnitSlotID].loopFrame16Step2 * 8;
                    if (this->units[DAT_CurrentUnitSlotID].unitType == OpenSHC::Map::Units::UT_A_HARCHER
                        && this->units[DAT_CurrentUnitSlotID].horseArcherShootingVariation != 4
                        && this->units[DAT_CurrentUnitSlotID].horseArcherShootingVariation != 5
                        && this->units[DAT_CurrentUnitSlotID].horseArcherShootingVariation != 6) {
                        this->units[DAT_CurrentUnitSlotID].overlayImageID
                            = this->units[DAT_CurrentUnitSlotID].gfxNumber;
                    }
                    break;
                case 9:
                    this->units[DAT_CurrentUnitSlotID].gfxNumber
                        = this->units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected
                        + this->units[DAT_CurrentUnitSlotID].animationSheetFrameOffset;
                    this->units[DAT_CurrentUnitSlotID].gfxNumber
                        += (this->units[DAT_CurrentUnitSlotID].loopFrame16Step2 * 8) / 2;
                    break;
                case 17:
                    this->units[DAT_CurrentUnitSlotID].gfxNumber
                        = this->units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected * 16
                        + this->units[DAT_CurrentUnitSlotID].animationSheetFrameOffset;
                    this->units[DAT_CurrentUnitSlotID].gfxNumber += this->units[DAT_CurrentUnitSlotID].loopFrame16;
                    break;
                case 12:
                    this->units[DAT_CurrentUnitSlotID].gfxNumber
                        = this->units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected
                        + this->units[DAT_CurrentUnitSlotID].animationSheetFrameOffset;
                    this->units[DAT_CurrentUnitSlotID].gfxNumber += this->units[DAT_CurrentUnitSlotID].loopFrame12 * 8;
                    break;
                case 21:
                    this->units[DAT_CurrentUnitSlotID].gfxNumber
                        = this->units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected
                        + this->units[DAT_CurrentUnitSlotID].animationSheetFrameOffset;
                    this->units[DAT_CurrentUnitSlotID].gfxNumber += this->units[DAT_CurrentUnitSlotID].loopFrame16 * 8;
                    this->units[DAT_CurrentUnitSlotID].overlayImageID
                        = this->units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 128
                        + this->units[DAT_CurrentUnitSlotID].animationSheetFrameOffset;
                    this->units[DAT_CurrentUnitSlotID].overlayImageID
                        += this->units[DAT_CurrentUnitSlotID].loopFrame16 * 8;
                    break;
                case 22: {
                    uint _correctedDirection
                        = (this->units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8;
                    this->units[DAT_CurrentUnitSlotID].gfxNumber = _correctedDirection + 337;
                    this->units[DAT_CurrentUnitSlotID].gfxNumber
                        += (this->units[DAT_CurrentUnitSlotID].loopFrame16 & 3) * 8;
                    _correctedDirection
                        = (this->units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected + 4) % 8;
                    this->units[DAT_CurrentUnitSlotID].overlayImageID = _correctedDirection + 465;
                    this->units[DAT_CurrentUnitSlotID].overlayImageID
                        += this->units[DAT_CurrentUnitSlotID].loopFrame16 * 8;
                    break;
                }
                case 19:
                    this->units[DAT_CurrentUnitSlotID].overlayImageID
                        = this->units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected
                        + this->units[DAT_CurrentUnitSlotID].animationSheetFrameOffset;
                    this->units[DAT_CurrentUnitSlotID].overlayImageID
                        += (this->units[DAT_CurrentUnitSlotID].loopFrame16Step2 / 2) * 8;
                    break;
                case 99:
                    this->units[DAT_CurrentUnitSlotID].imageID2
                        = this->units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected
                        + this->units[DAT_CurrentUnitSlotID].animationSheetFrameOffset;
                    this->units[DAT_CurrentUnitSlotID].imageID2
                        += (this->units[DAT_CurrentUnitSlotID].loopFrame16Step2 / 2) * 8;
                    break;
                case 20:
                    this->units[DAT_CurrentUnitSlotID].overlayImageID
                        = this->units[DAT_CurrentUnitSlotID].facingDirectionMapOrientationCorrected
                        + this->units[DAT_CurrentUnitSlotID].animationSheetFrameOffset;
                    this->units[DAT_CurrentUnitSlotID].overlayImageID
                        += (this->units[DAT_CurrentUnitSlotID].loopFrame16Step2 / 2) * 8;
                    break;
                }
                short* const _speedMatching = &this->units[DAT_CurrentUnitSlotID].destinationCursorCountdown;
                if (this->units[DAT_CurrentUnitSlotID].destinationCursorCountdown != 0) {
                    (*_speedMatching)--;
                }
                byte const _fadeType = this->units[DAT_CurrentUnitSlotID].fadeType;
                if (_fadeType != 0) {
                    if (_fadeType == 1) {
                        this->units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown
                            = DAT_UnitPropertiesDefinedData
                                  .FadeAlpha_Values_1_2[(char)this->units[DAT_CurrentUnitSlotID].fadeCounter];
                        ++this->units[DAT_CurrentUnitSlotID].fadeCounter;
                    } else if (_fadeType == 2) {
                        this->units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown
                            = DAT_UnitPropertiesDefinedData
                                  .FadeAlpha_Values_1_2[(char)this->units[DAT_CurrentUnitSlotID].fadeCounter];
                        ++this->units[DAT_CurrentUnitSlotID].fadeCounter;
                    } else if (_fadeType == 3) {
                        this->units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown
                            = DAT_UnitPropertiesDefinedData
                                  .FadeAlpha_Values_3[(char)this->units[DAT_CurrentUnitSlotID].fadeCounter];
                        ++this->units[DAT_CurrentUnitSlotID].fadeCounter;
                    } else {
                        this->units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown
                            = DAT_UnitPropertiesDefinedData
                                  .FadeAlpha_Values_4[(char)this->units[DAT_CurrentUnitSlotID].fadeCounter];
                        ++this->units[DAT_CurrentUnitSlotID].fadeCounter;
                    }
                    if (this->units[DAT_CurrentUnitSlotID].disappearFadeAlphaCountdown <= 0) {
                        this->units[DAT_CurrentUnitSlotID].fadeType = 0;
                        this->units[DAT_CurrentUnitSlotID].fadeCounter = 0;
                    }
                }
            }
            if (DAT_TileMapState.isViewFullyRaised == 0) {
                DAT_UpdateUnitsTracker = 0;
                return;
            }
            ++DAT_UpdateUnitsTracker;
        }

    }
}
}
