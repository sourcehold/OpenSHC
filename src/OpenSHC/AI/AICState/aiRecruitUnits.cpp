#include "../AICState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AIRecruitUnitChoice.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/AI/AIUnitBehaviourType.hpp"
#include "OpenSHC/AI/Tribes/AITribeIndex.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Player/Enums/BuildingEntryInfoEnum.hpp"
#include "OpenSHC/Game/TrailType.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"
#include "OpenSHC/Map/Units/Enums/UnitAcquisitionFailReason.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::Map::Units::UnitType;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADER 0x004D3AE0
    void AICState::aiRecruitUnits(int playerID)
    {
        int aiType = DAT_GameState.playerDataArray[playerID].aiType;
        // set here and not at the loop: the original keeps this 0 in ebx and compares and stores with it until the
        // loop gives unitType its first other value
        UnitType unitType = OpenSHC::Map::Units::UT_NONE;
        if (aiType == OpenSHC::AI::AIT_NULL) {
            return;
        }
        int aicIndex = aiType - 1;
        // no initial value: the original stores none (it is assigned before its only use, in the attacking arms)
        int behaviourType;
        BOOLEnum recruitDiggingUnit = FALSE;
        // a bool on purpose: the original keeps this flag in cl (xor cl, cl / mov cl, 1)
        bool isExtremeTrail = false;
        if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_SKIRMISH_AND_MULTIPLAYER
            && DAT_GameCore.isSkirmishTrail == TRUE && DAT_GameCore.currentTrailType == OpenSHC::Game::TT_EXTREME) {
            isExtremeTrail = true;
        }

        // the three RecruitInterval fields are laid out as Default, Weak, Strong, matching AIStrengthType
        int recruitInterval
            = (&this->aics[aicIndex].RecruitInterval)[DAT_GameState.playerDataArray[playerID].aiStrengthFeeling];
        int recruitCount;
        if (recruitInterval != 0) {
            recruitCount = AIRM_COUNT_WITH_INTERVAL;
        } else {
            recruitCount = AIRM_COUNT_WITHOUT_INTERVAL;
        }
        if (isExtremeTrail) {
            // AIRM_EXTREME_COUNT_* are one more than AIRM_COUNT_*; the original adds 1 instead of testing again
            recruitCount++;
        }

        if (DAT_GameState.playerDataArray[playerID].aiNervousActionsTracker > 0) {
            recruitCount = AIRM_NERVOUS_COUNT;
        } else {
            DAT_GameState.playerDataArray[playerID].aiRecruitIntervalTracker++;
            if (DAT_GameState.playerDataArray[playerID].aiRecruitIntervalTracker < recruitInterval) {
                return;
            }
        }

        DAT_GameState.playerDataArray[playerID].aiRecruitIntervalTracker = 0;
        if (DAT_GameState.playerDataArray[playerID].idlePeasantsCount <= 0) {
            return;
        }
        if (!DAT_GameState.playerDataArray[playerID].canStartSpending) {
            return;
        }

        if (DAT_GameState.playerDataArray[playerID].aiRecruitUnitChoiceState == OpenSHC::AI::AIRUC_DEFENSIVE) {
            int defTotal = this->aics[aicIndex].DefTotal;
            if (isExtremeTrail) {
                defTotal = defTotal * AETF_NUMERATOR / AETF_DENOMINATOR;
            }
            if (DAT_GameState.playerDataArray[playerID].aiNervousActionsTracker > 0) {
                defTotal *= AIRM_NERVOUS_DEF_TOTAL_MULTIPLIER;
            }
            if (DAT_GameState.playerDataArray[playerID].totalDefensiveTroops >= defTotal) {
                return;
            }
        } else if (DAT_GameState.playerDataArray[playerID].aiRecruitUnitChoiceState == OpenSHC::AI::AIRUC_RAIDING) {
            if (DAT_GameState.playerDataArray[playerID].totalRaidingTroops
                >= this->getCurrentDesiredAttackRaidUnitCount(aicIndex, playerID)) {
                return;
            }
        } else if (DAT_GameState.playerDataArray[playerID].aiRecruitUnitChoiceState == OpenSHC::AI::AIRUC_ATTACKING
            && DAT_GameState.playerDataArray[playerID].aiPlayerState != 0) {
            return;
        }

        AICSpecification* aic = &this->aics[aicIndex];
        // dead address-taking: keeps the pointer in its stack slot (the original reloads it at every use in the loop)
        if (false) {
            void keepInMemory(AICSpecification** value);
            keepInMemory(&aic);
        }
        if (this->aics[aicIndex].DefDiggingUnitMax != 0
            && DAT_TileMapState.countUnfinishedMoatTilesForPlayer(playerID) != 0) {
            int diggerTribeID
                = DAT_GameState.playerDataArray[playerID].aiTribeIDs[OpenSHC::AI::Tribes::AITI_MOAT_DIGGERS];
            if (diggerTribeID == 0
                || DAT_GameState.playerDataArray[playerID].aiTribeUIDs[OpenSHC::AI::Tribes::AITI_MOAT_DIGGERS]
                    != DAT_TribesState.tribes[diggerTribeID].uid
                || DAT_TribesState.tribes[diggerTribeID].size < this->aics[aicIndex].DefDiggingUnitMax) {
                recruitDiggingUnit = TRUE;
            }
        }

        for (int i = 0; i < recruitCount; i++) {
            if (recruitDiggingUnit && (SEC_RNG.currentNumber2 & 1) != 0) {
                recruitDiggingUnit = FALSE;
            }

            if (recruitDiggingUnit) {
                if (DAT_GameState.playerDataArray[playerID]
                        .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_BARRACKS]
                        .id
                    != 0) {
                    unitType = (UnitType)aic->DefDiggingUnit;
                } else if (DAT_GameState.playerDataArray[playerID]
                               .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MERCENARYPOST]
                               .id
                    != 0) {
                    unitType = (UnitType)aic->DefDiggingUnit;
                } else {
                    return;
                }
            } else if (DAT_GameState.playerDataArray[playerID].aiRecruitUnitChoiceState
                == OpenSHC::AI::AIRUC_DEFENSIVE) {
                // the AIC lists eight defensive units, DefUnit1 to DefUnit8
                if (DAT_GameState.playerDataArray[playerID].aiDefUnitChoiceIndex >= 8) {
                    DAT_GameState.playerDataArray[playerID].aiDefUnitChoiceIndex = 0;
                }
                if ((&this->aics[aicIndex].DefUnit1)[DAT_GameState.playerDataArray[playerID].aiDefUnitChoiceIndex]
                    == 0) {
                    DAT_GameState.playerDataArray[playerID].aiDefUnitChoiceIndex = 0;
                }
                unitType = (UnitType)(&this->aics[aicIndex]
                        .DefUnit1)[DAT_GameState.playerDataArray[playerID].aiDefUnitChoiceIndex];
                ++DAT_GameState.playerDataArray[playerID].aiDefUnitChoiceIndex;
            } else if (DAT_GameState.playerDataArray[playerID].aiRecruitUnitChoiceState == OpenSHC::AI::AIRUC_RAIDING) {
                // the AIC lists eight raiding units, RaidUnit1 to RaidUnit8
                if (DAT_GameState.playerDataArray[playerID].aiRaidUnitChoiceIndex >= 8) {
                    DAT_GameState.playerDataArray[playerID].aiRaidUnitChoiceIndex = 0;
                }
                if ((&this->aics[aicIndex].RaidUnit1)[DAT_GameState.playerDataArray[playerID].aiRaidUnitChoiceIndex]
                    == 0) {
                    DAT_GameState.playerDataArray[playerID].aiRaidUnitChoiceIndex = 0;
                }
                unitType = (UnitType)(&this->aics[aicIndex]
                        .RaidUnit1)[DAT_GameState.playerDataArray[playerID].aiRaidUnitChoiceIndex];
                ++DAT_GameState.playerDataArray[playerID].aiRaidUnitChoiceIndex;
            } else if (DAT_GameState.playerDataArray[playerID].aiRecruitUnitChoiceState
                == OpenSHC::AI::AIRUC_ATTACKING) {
                behaviourType = this->randomlySelectAttackUnitTypeToRecruit(playerID);
                unitType = this->getUnitTypeForUnitBehaviourType(playerID, (AIUnitBehaviourType)behaviourType);
            }
            if (unitType == OpenSHC::Map::Units::UT_NONE) {
                return;
            }

            int buildingID;
            if (unitType == OpenSHC::Map::Units::UT_E_ENGINEER) {
                buildingID = DAT_GameState.playerDataArray[playerID]
                                 .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ENGINEERSGUILD]
                                 .id;
            } else if (unitType == OpenSHC::Map::Units::UT_E_LADDER) {
                buildingID = DAT_GameState.playerDataArray[playerID]
                                 .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ENGINEERSGUILD]
                                 .id;
            } else if (unitType == OpenSHC::Map::Units::UT_TUNNELER) {
                buildingID = DAT_GameState.playerDataArray[playerID]
                                 .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_TUNNELERSGUILD]
                                 .id;
            } else if (unitType == OpenSHC::Map::Units::UT_E_MONK) {
                buildingID = DAT_BuildingsState.findFirstBuildingIDForPlayerAndType(
                    playerID, OpenSHC::Map::Buildings::BT_CATHEDRAL);
            } else if (unitType < OpenSHC::Map::Units::UT_A_ARCHER) {
                buildingID = DAT_GameState.playerDataArray[playerID]
                                 .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_BARRACKS]
                                 .id;
            } else {
                buildingID = DAT_GameState.playerDataArray[playerID]
                                 .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MERCENARYPOST]
                                 .id;
            }
            if (buildingID == 0) {
                return;
            }

            int unitID;
            if (unitType == OpenSHC::Map::Units::UT_E_ENGINEER) {
                unitID = DAT_UnitsState.nonEuroRecruit(unitType, buildingID, playerID, 0);
            } else if (unitType == OpenSHC::Map::Units::UT_E_LADDER) {
                unitID = DAT_UnitsState.nonEuroRecruit(unitType, buildingID, playerID, 0);
            } else if (unitType == OpenSHC::Map::Units::UT_TUNNELER) {
                unitID = DAT_UnitsState.nonEuroRecruit(unitType, buildingID, playerID, 0);
            } else if (unitType == OpenSHC::Map::Units::UT_E_MONK) {
                unitID = DAT_UnitsState.nonEuroRecruit(unitType, buildingID, playerID, 0);
            } else if (unitType < OpenSHC::Map::Units::UT_A_ARCHER) {
                unitID = DAT_UnitsState.euroRecruit(unitType, buildingID, playerID, 0);
            } else {
                unitID = DAT_UnitsState.nonEuroRecruit(unitType, buildingID, playerID, 0);
            }

            if (unitID == 0) {
                // the recruit failed for a missing weapon or armour: plan to buy it
                if (aic->tradeAmountEquipment <= 0) {
                    return;
                }
                if (DAT_UnitsState.euroUnitAcquisitionFailReason != OpenSHC::Map::Units::Enums::UAFR_MISSING_RESOURCE) {
                    return;
                }
                if (DAT_GameState.playerDataArray[playerID].aiNervousActionsTracker > 0) {
                    DAT_GameState.playerDataArray[playerID]
                        .resourcesToAcquireArray[DAT_UnitsState.euroUnitRequiredResource]
                        = AIRM_NERVOUS_EQUIPMENT_TO_BUY;
                } else {
                    DAT_GameState.playerDataArray[playerID]
                        .resourcesToAcquireArray[DAT_UnitsState.euroUnitRequiredResource]
                        = aic->tradeAmountEquipment;
                }
                return;
            }

            if (recruitDiggingUnit) {
                this->aiAddUnitToMoatDiggerTribe(unitID);
            } else if (DAT_GameState.playerDataArray[playerID].aiRecruitUnitChoiceState
                == OpenSHC::AI::AIRUC_DEFENSIVE) {
                if (DAT_GameState.playerDataArray[playerID].totalDefensiveTroops >= aic->DefWalls) {
                    this->addUnitToSmallestPatrolTribe(unitID);
                } else {
                    this->assignUnitToATribe(unitID);
                }
            } else if (DAT_GameState.playerDataArray[playerID].aiRecruitUnitChoiceState == OpenSHC::AI::AIRUC_RAIDING) {
                this->aiAssignUnitToRaidTribe(unitID);
            } else if (DAT_GameState.playerDataArray[playerID].aiRecruitUnitChoiceState
                == OpenSHC::AI::AIRUC_ATTACKING) {
                this->addUnitToItsTribe(unitID, behaviourType);
            }
        }
    }
}
}
