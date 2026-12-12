#include "../AICState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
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
        int aiType = DAT_GameState::instance.playerDataArray[playerID].aiType;
        if (aiType == OpenSHC::AI::AIT_NULL) {
            return;
        }
        int aicIndex = aiType - 1;
        // declared this early (not at the loop) because its live range decides the allocation: +1.0 in quick_diff
        int behaviourType = 0;
        BOOLEnum recruitDiggingUnit = FALSE;
        // a bool on purpose: the original keeps this flag in cl (xor cl, cl / mov cl, 1)
        bool isExtremeTrail = false;
        if (DAT_GameCore::instance.gameMode_2 == OpenSHC::Game::GM_SKIRMISH_AND_MULTIPLAYER
            && DAT_GameCore::instance.isSkirmishTrail == TRUE
            && DAT_GameCore::instance.currentTrailType == OpenSHC::Game::TT_EXTREME) {
            isExtremeTrail = true;
        }

        // the three RecruitInterval fields are laid out as Default, Weak, Strong, matching AIStrengthType
        int recruitInterval = (&this->aics[aicIndex]
                .RecruitInterval)[DAT_GameState::instance.playerDataArray[playerID].aiStrengthFeeling];
        int recruitCount;
        if (recruitInterval != 0) {
            recruitCount = 1;
        } else {
            recruitCount = 2;
        }
        if (isExtremeTrail) {
            if (recruitInterval != 0) {
                recruitCount = 2;
            } else {
                recruitCount = 3;
            }
        }

        if (DAT_GameState::instance.playerDataArray[playerID].aiNervousActionsTracker > 0) {
            recruitCount = 4;
        } else {
            DAT_GameState::instance.playerDataArray[playerID].aiRecruitIntervalTracker++;
            if (DAT_GameState::instance.playerDataArray[playerID].aiRecruitIntervalTracker < recruitInterval) {
                return;
            }
        }

        DAT_GameState::instance.playerDataArray[playerID].aiRecruitIntervalTracker = 0;
        if (DAT_GameState::instance.playerDataArray[playerID].idlePeasantsCount <= 0) {
            return;
        }
        if (!DAT_GameState::instance.playerDataArray[playerID].canStartSpending) {
            return;
        }

        if (DAT_GameState::instance.playerDataArray[playerID].aiRecruitUnitChoiceState
            == OpenSHC::AI::AIRUC_DEFENSIVE) {
            int defTotal = this->aics[aicIndex].DefTotal;
            if (isExtremeTrail) {
                defTotal = defTotal * 4 / 3;
            }
            if (DAT_GameState::instance.playerDataArray[playerID].aiNervousActionsTracker > 0) {
                defTotal *= 4;
            }
            if (DAT_GameState::instance.playerDataArray[playerID].totalDefensiveTroopsUnk >= defTotal) {
                return;
            }
        } else if (DAT_GameState::instance.playerDataArray[playerID].aiRecruitUnitChoiceState
            == OpenSHC::AI::AIRUC_RAIDING) {
            if (DAT_GameState::instance.playerDataArray[playerID].totalRaidingTroopsUnk >= MACRO_CALL_MEMBER(
                    OpenSHC::AI::AICState_Func::getCurrentDesiredAttackRaidUnitCount, this)(aicIndex, playerID)) {
                return;
            }
        } else if (DAT_GameState::instance.playerDataArray[playerID].aiRecruitUnitChoiceState
                == OpenSHC::AI::AIRUC_ATTACKING
            && DAT_GameState::instance.playerDataArray[playerID].aiPlayerState != 0) {
            return;
        }

        if (this->aics[aicIndex].DefDiggingUnitMax != 0
            && MACRO_CALL_MEMBER(
                   OpenSHC::Map::TileMapState_Func::countUnfinishedMoatTilesForPlayer, DAT_TileMapState::ptr)(playerID)
                != 0) {
            int diggerTribeID
                = DAT_GameState::instance.playerDataArray[playerID].aiTribeIDs[OpenSHC::AI::Tribes::AITI_MOAT_DIGGERS];
            if (diggerTribeID == 0
                || DAT_GameState::instance.playerDataArray[playerID].aiTribeUIDs[OpenSHC::AI::Tribes::AITI_MOAT_DIGGERS]
                    != DAT_TribesState::instance.tribes[diggerTribeID].uid
                || DAT_TribesState::instance.tribes[diggerTribeID].size < this->aics[aicIndex].DefDiggingUnitMax) {
                recruitDiggingUnit = TRUE;
            }
        }

        UnitType unitType = OpenSHC::Map::Units::UT_NONE;
        for (int i = 0; i < recruitCount; i++) {
            if (recruitDiggingUnit && (SEC_RNG::instance.currentNumber2 & 1) != 0) {
                recruitDiggingUnit = FALSE;
            }

            if (recruitDiggingUnit) {
                if (DAT_GameState::instance.playerDataArray[playerID]
                        .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_BARRACKS]
                        .id
                    != 0) {
                    unitType = (UnitType)this->aics[aicIndex].DefDiggingUnit;
                } else if (DAT_GameState::instance.playerDataArray[playerID]
                               .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MERCENARYPOST]
                               .id
                    != 0) {
                    unitType = (UnitType)this->aics[aicIndex].DefDiggingUnit;
                } else {
                    return;
                }
            } else if (DAT_GameState::instance.playerDataArray[playerID].aiRecruitUnitChoiceState
                == OpenSHC::AI::AIRUC_DEFENSIVE) {
                // the AIC lists eight defensive units, DefUnit1 to DefUnit8
                if (DAT_GameState::instance.playerDataArray[playerID].aiDefUnitChoiceIndex >= 8) {
                    DAT_GameState::instance.playerDataArray[playerID].aiDefUnitChoiceIndex = 0;
                }
                if ((&this->aics[aicIndex]
                            .DefUnit1)[DAT_GameState::instance.playerDataArray[playerID].aiDefUnitChoiceIndex]
                    == 0) {
                    DAT_GameState::instance.playerDataArray[playerID].aiDefUnitChoiceIndex = 0;
                }
                unitType = (UnitType)(&this->aics[aicIndex]
                        .DefUnit1)[DAT_GameState::instance.playerDataArray[playerID].aiDefUnitChoiceIndex];
                ++DAT_GameState::instance.playerDataArray[playerID].aiDefUnitChoiceIndex;
            } else if (DAT_GameState::instance.playerDataArray[playerID].aiRecruitUnitChoiceState
                == OpenSHC::AI::AIRUC_RAIDING) {
                // the AIC lists eight raiding units, RaidUnit1 to RaidUnit8
                if (DAT_GameState::instance.playerDataArray[playerID].aiRaidUnitChoiceIndex >= 8) {
                    DAT_GameState::instance.playerDataArray[playerID].aiRaidUnitChoiceIndex = 0;
                }
                if ((&this->aics[aicIndex]
                            .RaidUnit1)[DAT_GameState::instance.playerDataArray[playerID].aiRaidUnitChoiceIndex]
                    == 0) {
                    DAT_GameState::instance.playerDataArray[playerID].aiRaidUnitChoiceIndex = 0;
                }
                unitType = (UnitType)(&this->aics[aicIndex]
                        .RaidUnit1)[DAT_GameState::instance.playerDataArray[playerID].aiRaidUnitChoiceIndex];
                ++DAT_GameState::instance.playerDataArray[playerID].aiRaidUnitChoiceIndex;
            } else if (DAT_GameState::instance.playerDataArray[playerID].aiRecruitUnitChoiceState
                == OpenSHC::AI::AIRUC_ATTACKING) {
                behaviourType = MACRO_CALL_MEMBER(
                    OpenSHC::AI::AICState_Func::randomlySelectAttackUnitTypeToRecruit, this)(playerID);
                unitType = MACRO_CALL_MEMBER(OpenSHC::AI::AICState_Func::getUnitTypeForUnitBehaviourType, this)(
                    playerID, (AIUnitBehaviourType)behaviourType);
            }
            if (unitType == OpenSHC::Map::Units::UT_NONE) {
                return;
            }

            int buildingID;
            if (unitType == OpenSHC::Map::Units::UT_E_ENGINEER) {
                buildingID = DAT_GameState::instance.playerDataArray[playerID]
                                 .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ENGINEERSGUILD]
                                 .id;
            } else if (unitType == OpenSHC::Map::Units::UT_E_LADDER) {
                buildingID = DAT_GameState::instance.playerDataArray[playerID]
                                 .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_ENGINEERSGUILD]
                                 .id;
            } else if (unitType == OpenSHC::Map::Units::UT_TUNNELER) {
                buildingID = DAT_GameState::instance.playerDataArray[playerID]
                                 .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_TUNNELERSGUILD]
                                 .id;
            } else if (unitType == OpenSHC::Map::Units::UT_E_MONK) {
                buildingID = MACRO_CALL_MEMBER(
                    OpenSHC::Map::Buildings::BuildingsState_Func::findFirstBuildingIDForPlayerAndType,
                    DAT_BuildingsState::ptr)(playerID, OpenSHC::Map::Buildings::BT_CATHEDRAL);
            } else if (unitType < OpenSHC::Map::Units::UT_A_ARCHER) {
                buildingID = DAT_GameState::instance.playerDataArray[playerID]
                                 .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_BARRACKS]
                                 .id;
            } else {
                buildingID = DAT_GameState::instance.playerDataArray[playerID]
                                 .buildingEntryInfos[OpenSHC::Game::Player::Enums::BEIE_MERCENARYPOST]
                                 .id;
            }
            if (buildingID == 0) {
                return;
            }

            int unitID;
            if (unitType == OpenSHC::Map::Units::UT_E_ENGINEER) {
                unitID = MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::nonEuroRecruit, DAT_UnitsState::ptr)(
                    unitType, buildingID, playerID, 0);
            } else if (unitType == OpenSHC::Map::Units::UT_E_LADDER) {
                unitID = MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::nonEuroRecruit, DAT_UnitsState::ptr)(
                    unitType, buildingID, playerID, 0);
            } else if (unitType == OpenSHC::Map::Units::UT_TUNNELER) {
                unitID = MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::nonEuroRecruit, DAT_UnitsState::ptr)(
                    unitType, buildingID, playerID, 0);
            } else if (unitType == OpenSHC::Map::Units::UT_E_MONK) {
                unitID = MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::nonEuroRecruit, DAT_UnitsState::ptr)(
                    unitType, buildingID, playerID, 0);
            } else if (unitType < OpenSHC::Map::Units::UT_A_ARCHER) {
                unitID = MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::euroRecruit, DAT_UnitsState::ptr)(
                    unitType, buildingID, playerID, 0);
            } else {
                unitID = MACRO_CALL_MEMBER(OpenSHC::Map::Units::UnitsState_Func::nonEuroRecruit, DAT_UnitsState::ptr)(
                    unitType, buildingID, playerID, 0);
            }

            if (unitID == 0) {
                // the recruit failed for a missing weapon or armour: plan to buy it
                if (this->aics[aicIndex].tradeAmountEquipment <= 0) {
                    return;
                }
                if (DAT_UnitsState::instance.euroUnitAcquisitionFailReason
                    != OpenSHC::Map::Units::Enums::UAFR_MISSING_RESOURCE) {
                    return;
                }
                if (DAT_GameState::instance.playerDataArray[playerID].aiNervousActionsTracker > 0) {
                    DAT_GameState::instance.playerDataArray[playerID]
                        .resourcesToAcquireArray[DAT_UnitsState::instance.euroUnitRequiredResource] = 5;
                } else {
                    DAT_GameState::instance.playerDataArray[playerID]
                        .resourcesToAcquireArray[DAT_UnitsState::instance.euroUnitRequiredResource]
                        = this->aics[aicIndex].tradeAmountEquipment;
                }
                return;
            }

            if (recruitDiggingUnit) {
                MACRO_CALL_MEMBER(OpenSHC::AI::AICState_Func::aiAddUnitToMoatDiggerTribe, this)(unitID);
            } else if (DAT_GameState::instance.playerDataArray[playerID].aiRecruitUnitChoiceState
                == OpenSHC::AI::AIRUC_DEFENSIVE) {
                if (DAT_GameState::instance.playerDataArray[playerID].totalDefensiveTroopsUnk
                    >= this->aics[aicIndex].DefWalls) {
                    MACRO_CALL_MEMBER(OpenSHC::AI::AICState_Func::addUnitToSmallestPatrolTribe, this)(unitID);
                } else {
                    MACRO_CALL_MEMBER(OpenSHC::AI::AICState_Func::assignUnitToATribe, this)(unitID);
                }
            } else if (DAT_GameState::instance.playerDataArray[playerID].aiRecruitUnitChoiceState
                == OpenSHC::AI::AIRUC_RAIDING) {
                MACRO_CALL_MEMBER(OpenSHC::AI::AICState_Func::aiAssignUnitToDefensiveTribe, this)(unitID);
            } else if (DAT_GameState::instance.playerDataArray[playerID].aiRecruitUnitChoiceState
                == OpenSHC::AI::AIRUC_ATTACKING) {
                MACRO_CALL_MEMBER(OpenSHC::AI::AICState_Func::addUnitToItsTribe, this)(unitID, behaviourType);
            }
        }
    }
}
}
