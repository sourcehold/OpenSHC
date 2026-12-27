#include "../TroopValueState.func.hpp"

#include "OpenSHC/Audio/mss/SoundSystem.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/Enums/AttackWaveState.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_AttackInfoDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_SoundSystemState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Game::GameMode2;
        using Map::MapType2;
        using Map::Units::SomeTribeBehaviorType;
        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00520920
        // FUNCTION: STRONGHOLDCRUSADER 0x005205A0
        void TroopValueState::executeAttackWaveTargetAssignment(int param_1)
        {
            int _tribeSizeSumLimit;
            int _siegeArcherBudget = 0;
            int _siegeHackBudget = 0;
            int _playerID = DAT_TroopValueState.attackInfo.attackWavePlayerIDArray[param_1];
            if ((DAT_GameCore.gameMode_2 == Game::GM_CUSTOM_MAP)
                && (DAT_MapPropertiesState.SEC_U3_MapType2_1 == Map::MT_SIEGE)) {
                _playerID = 2;
                _siegeArcherBudget = ARSR_SIEGE_MAP_ARCHER_POINTS_DELAY;
                _siegeHackBudget = -1;
            }
            DAT_TroopValueState.attackInfo.attackWaveTicker[param_1]++;
            if (DAT_TroopValueState.attackInfo.attackWaveTicker[param_1]
                < DAT_AttackInfoDefinedData.AIAttackWaveTargetDelay[DAT_TroopValueState.attackInfo.attacker]) {
                return;
            }
            DAT_TroopValueState.attackInfo.attackWaveTicker[param_1] = 0;
            DAT_TroopValueState.attackInfo.value10++;
            BOOLEnum _canReachSignpostZone = DAT_GameState.canKeepReachSignpostZone(
                DAT_GameSynchronyState.currentPlayerSlotID, _playerID, param_1);
            if ((_canReachSignpostZone) && (DAT_TroopValueState.attackInfo.attacker != 8)) {
                DAT_TroopValueState.attackInfo.attackWaveStates[param_1] = Map::Enums::AWS_DELAYED_TARGET_ASSIGNMENT;
                DAT_TroopValueState.attackInfo.attackWaveTicker[param_1] = 10000;
                DAT_TroopValueState.attackInfo.attackWaveSignpostShorts[param_1] = 0;
                return;
            }
            DAT_TroopValueState.attackInfo.attackStageCounter++;
            this->aiRecomputeAttacksAndScanAttackPoints(FALSE, param_1);
            if (DAT_TroopValueState.attackInfo.playerInfo[_playerID - 1].minGatePathCost
                < DAT_TroopValueState.attackInfo.playerInfo[_playerID - 1].minHackPathCost) {
                DAT_TroopValueState.attackInfo.maxGateAttackTribes++;
            }
            if (DAT_TroopValueState.attackInfo.attacker == 8) {
                if (10 <= DAT_TroopValueState.attackInfo.attackStageCounter) {
                    DAT_TroopValueState.attackInfo.attackWaveTicker[param_1] = 0;
                    DAT_TroopValueState.attackInfo.attackWaveStates[param_1] = Map::Enums::AWS_ENDED;
                    DAT_SoundSystemState.handleBattleEndMusicTransition();
                    return;
                }
                _canReachSignpostZone = DAT_GameState.canKeepReachSignpostZone(
                    DAT_GameSynchronyState.currentPlayerSlotID, _playerID, param_1);
                if (_canReachSignpostZone && DAT_TroopValueState.attackInfo.playerInfo[_playerID - 1].gate2 != 0) {
                    this->sortAttackInfoTribeIDArrayBasedOn(param_1, 1000, 10000, Map::Units::STBT_0x3f6);
                    this->applyTribeBehaviorTypes(Map::Units::STBT_0x3f6, Map::Units::STBT_1, 0, 10);
                }
                _tribeSizeSumLimit = DAT_TroopValueState.attackInfo.playerInfo[_playerID - 1].town3;
                if (_tribeSizeSumLimit) {
                    this->sortAttackInfoTribeIDArrayBasedOn(param_1, 1000, _tribeSizeSumLimit, Map::Units::STBT_0x3f5);
                    this->applyTribeBehaviorTypes(Map::Units::STBT_0x3f5, Map::Units::STBT_1, 0, 20);
                }
                this->sortAttackInfoTribeIDArrayBasedOn(param_1, 1000,
                    DAT_TroopValueState.attackInfo.playerInfo[_playerID - 1].hack3, Map::Units::STBT_0x3f2);
                this->applyTribeBehaviorTypes(Map::Units::STBT_0x3f2, Map::Units::STBT_1, 0, 10);
                return;
            }
            DAT_TroopValueState.attackInfo.reservedTroopBudget = 0;
            if (DAT_TroopValueState.attackInfo.catapults) {
                DAT_TroopValueState.attackInfo.reservedTroopBudget
                    = DAT_AttackInfoDefinedData.AIReservedTroopBudget[DAT_TroopValueState.attackInfo.attacker];
                if (DAT_TroopValueState.attackInfo.zoneSize < AZSZ_SMALL) {
                    DAT_TroopValueState.attackInfo.reservedTroopBudget += ARSR_SMALL_ZONE_EXTRA_RESERVED;
                }
                this->sortAttackInfoTribeIDArrayBasedOn(param_1, 1, 10000, Map::Units::STBT_0x401);
                this->applyTribeBehaviorTypes(Map::Units::STBT_0x401, Map::Units::STBT_1, 0, 50);
            }
            if ((DAT_TroopValueState.attackInfo.lord2)
                && (ARSR_LORD
                    < DAT_TroopValueState.attackInfo.value10 - DAT_TroopValueState.attackInfo.reservedTroopBudget)) {
                if (DAT_TroopValueState.attackInfo.attacker == 4) {
                    DAT_TroopValueState.attackInfo.maxLordAttackTribes *= 2;
                }
                this->sortAttackInfoTribeIDArrayBasedOn(
                    param_1, DAT_TroopValueState.attackInfo.maxLordAttackTribes, 1000, Map::Units::STBT_0x3fd);
                this->assignBehaviorTypeToNearbyTribes(Map::Units::STBT_0x3fd, 1, 0, 1);
            }
            if (DAT_TroopValueState.attackInfo.attacker == 3) {
                DAT_TroopValueState.attackInfo.playerInfo[_playerID - 1].town3 *= 2;
            }
            int _limit = DAT_TroopValueState.attackInfo.playerInfo[_playerID - 1].town3;
            if ((_limit)
                && (ARSR_TOWN
                    < DAT_TroopValueState.attackInfo.value10 - DAT_TroopValueState.attackInfo.reservedTroopBudget)) {
                this->sortAttackInfoTribeIDArrayBasedOn(
                    param_1, DAT_TroopValueState.attackInfo.maxTownAttackTribes, _limit, Map::Units::STBT_0x3f5);
                this->applyTribeBehaviorTypes(Map::Units::STBT_0x3f5, Map::Units::STBT_1, 0, 20);
            }
            _canReachSignpostZone = DAT_GameState.canKeepReachSignpostZoneViaPathfinder(
                DAT_GameSynchronyState.currentPlayerSlotID, _playerID, param_1);
            if (_canReachSignpostZone) {
                this->sortAttackInfoTribeIDArrayBasedOn(
                    param_1, DAT_TroopValueState.attackInfo.maxWallScaleTribes, 10000, Map::Units::STBT_0x3fa);
                this->applyTribeBehaviorTypes(Map::Units::STBT_7, Map::Units::STBT_1, 10, 20);
            }
            if (0 < DAT_TroopValueState.attackInfo.playerInfo[_playerID - 1].moat3
                && ARSR_MOAT
                    < DAT_TroopValueState.attackInfo.value10 - DAT_TroopValueState.attackInfo.reservedTroopBudget) {
                if (DAT_TroopValueState.attackInfo.attacker == 4) {
                    DAT_TroopValueState.attackInfo.maxMoatAttackTribes
                        = DAT_TroopValueState.attackInfo.maxMoatAttackTribes / 2;
                }
                this->sortAttackInfoTribeIDArrayBasedOn(param_1, DAT_TroopValueState.attackInfo.maxMoatAttackTribes,
                    DAT_TroopValueState.attackInfo.playerInfo[_playerID - 1].moat3, Map::Units::STBT_0x3f7);
                this->applyTribeBehaviorTypes(Map::Units::STBT_0x3f7, Map::Units::STBT_1, 10, 10);
                DAT_TroopValueState.attackInfo.tribesToSortCount
                    = DAT_TroopValueState.attackInfo.behaviorAssignedTribeCount;
            }
            this->sortAttackInfoTribeIDArrayBasedOn(param_1, 1000, 10000, Map::Units::STBT_0x418);
            this->applyTribeBehaviorTypes(Map::Units::STBT_0x418, Map::Units::STBT_1, 20, 70);
            this->sortAttackInfoTribeIDArrayBasedOn(param_1, 1000, 10000, Map::Units::STBT_0x419);
            this->applyTribeBehaviorTypes(Map::Units::STBT_0x419, Map::Units::STBT_1, 20, 70);
            if (DAT_TroopValueState.attackInfo.playerInfo[_playerID - 1].gate2 != 0) {
                this->sortAttackInfoTribeIDArrayBasedOn(param_1, 2, 10000, Map::Units::STBT_0x41a);
                this->applyTribeBehaviorTypes(Map::Units::STBT_0x41a, Map::Units::STBT_1, 10, 30);
            }
            this->sortAttackInfoTribeIDArrayBasedOn(param_1, 1000, 10000, Map::Units::STBT_0x41b);
            this->applyTribeBehaviorTypes(Map::Units::STBT_0x41b, Map::Units::STBT_1, 20, 20);
            if ((0 < DAT_TroopValueState.attackInfo.archerPoints)
                && (DAT_TroopValueState.attackInfo.value10 - DAT_TroopValueState.attackInfo.reservedTroopBudget
                    > _siegeArcherBudget + 1)) {
                DAT_TroopValueState.attackInfo.attackWaveRetargetCount++;
                this->sortAttackInfoTribeIDArrayBasedOn(
                    param_1, DAT_TroopValueState.attackInfo.archerPoints, 10000, Map::Units::STBT_0x3fc);
                this->applyTribeBehaviorTypes(Map::Units::STBT_0x3fc, Map::Units::STBT_1, 0, 5);
            }
            if (DAT_TroopValueState.attackInfo.people3) {
                this->sortAttackInfoTribeIDArrayBasedOn(param_1, DAT_TroopValueState.attackInfo.maxPeopleAttackTribes,
                    DAT_TroopValueState.attackInfo.people3, Map::Units::STBT_0x3fb);
                this->applyTribeBehaviorTypes(Map::Units::STBT_0x3fb, Map::Units::STBT_1, 5, 30);
            }
            if (DAT_TroopValueState.attackInfo.playerInfo[_playerID - 1].gate2 != 0
                && ARSR_GATE
                    < DAT_TroopValueState.attackInfo.value10 - DAT_TroopValueState.attackInfo.reservedTroopBudget) {
                this->sortAttackInfoTribeIDArrayBasedOn(
                    param_1, DAT_TroopValueState.attackInfo.maxGateAttackTribes, 10000, Map::Units::STBT_0x3f6);
                this->applyTribeBehaviorTypes(Map::Units::STBT_0x3f6, Map::Units::STBT_1, 0, 10);
            }
            _limit = DAT_TroopValueState.attackInfo.playerInfo[_playerID - 1].wide3;
            if ((_limit)
                && (ARSR_SIEGE_ENGINES
                    < DAT_TroopValueState.attackInfo.value10 - DAT_TroopValueState.attackInfo.reservedTroopBudget)) {
                this->sortAttackInfoTribeIDArrayBasedOn(param_1, _limit, 10000, Map::Units::STBT_0x413);
                this->applyTribeBehaviorTypes(Map::Units::STBT_0x413, Map::Units::STBT_1, 0, 40);
            }
            _limit = DAT_TroopValueState.attackInfo.playerInfo[_playerID - 1].wide3;
            if (_limit) {
                this->sortAttackInfoTribeIDArrayBasedOn(param_1, _limit, 10000, Map::Units::STBT_0x414);
                this->applyTribeBehaviorTypes(Map::Units::STBT_0x414, Map::Units::STBT_1, 0, 40);
            }
            this->sortAttackInfoTribeIDArrayBasedOn(param_1, 1000, 10000, Map::Units::STBT_0x411);
            this->assignBehaviorTypeAndLinkSupportTribe(param_1, _playerID, Map::Units::STBT_0x411, 0, 20);
            if ((LDTC_MIN_LADDERMEN
                    < DAT_TroopValueState.attackInfo.aiTribeSizesPerTribeType[AI::Tribes::AITT_LADDERMEN])
                && (ARSR_LADDERS
                    < DAT_TroopValueState.attackInfo.value10 - DAT_TroopValueState.attackInfo.reservedTroopBudget)) {
                _tribeSizeSumLimit = DAT_TroopValueState.attackInfo.playerInfo[_playerID - 1].scale3;
                if (1 < _tribeSizeSumLimit) {
                    if (_tribeSizeSumLimit <= LDTC_FEW_SCALE_POINTS) {
                        this->sortAttackInfoTribeIDArrayBasedOn(
                            param_1, LDTC_TRIBES_FEW_SCALE_POINTS, 10000, Map::Units::STBT_0x3f4);
                    } else if (_tribeSizeSumLimit <= LDTC_SOME_SCALE_POINTS) {
                        this->sortAttackInfoTribeIDArrayBasedOn(
                            param_1, LDTC_TRIBES_SOME_SCALE_POINTS, 10000, Map::Units::STBT_0x3f4);
                    } else if (_tribeSizeSumLimit <= LDTC_MANY_SCALE_POINTS) {
                        this->sortAttackInfoTribeIDArrayBasedOn(
                            param_1, LDTC_TRIBES_MANY_SCALE_POINTS, 10000, Map::Units::STBT_0x3f4);
                    } else {
                        this->sortAttackInfoTribeIDArrayBasedOn(
                            param_1, LDTC_TRIBES_MOST_SCALE_POINTS, 10000, Map::Units::STBT_0x3f4);
                    }
                    this->applyTribeBehaviorTypes(Map::Units::STBT_0x3f4, Map::Units::STBT_5, 0, 25);
                }
                if (DAT_TroopValueState.attackInfo.tribesToSortCount) {
                    this->sortAttackInfoTribeIDArrayBasedOn(
                        param_1, DAT_TroopValueState.attackInfo.tribesToSortCount, 10000, Map::Units::STBT_0x3f4);
                    this->applyTribeBehaviorTypes(Map::Units::STBT_0x3fc, Map::Units::STBT_1, 0, 20);
                }
            }
            if (DAT_TroopValueState.attackInfo.value10 - DAT_TroopValueState.attackInfo.reservedTroopBudget
                > _siegeHackBudget + ARSR_WALL_HACKING) {
                this->sortAttackInfoTribeIDArrayBasedOn(param_1, 1000,
                    DAT_TroopValueState.attackInfo.playerInfo[_playerID - 1].hack3, Map::Units::STBT_0x3f2);
                this->applyTribeBehaviorTypes(Map::Units::STBT_0x3f2, ((SomeTribeBehaviorType)0), 0, 10);
            }
            _tribeSizeSumLimit = DAT_TroopValueState.attackInfo.playerInfo[_playerID - 1].moat3;
            if ((0 < _tribeSizeSumLimit)
                && (ARSR_MOAT_FILLING
                    < DAT_TroopValueState.attackInfo.value10 - DAT_TroopValueState.attackInfo.reservedTroopBudget)) {
                this->sortAttackInfoTribeIDArrayBasedOn(param_1, 1000, _tribeSizeSumLimit, Map::Units::STBT_0x3f7);
                this->applyTribeBehaviorTypes(Map::Units::STBT_0x3f7, Map::Units::STBT_1, 10, 5);
            }
            if (DAT_TroopValueState.attackInfo.knights
                && DAT_TroopValueState.attackInfo.playerInfo[_playerID - 1].gate2 != 0
                && ARSR_KNIGHTS_AT_GATE
                    < DAT_TroopValueState.attackInfo.value10 - DAT_TroopValueState.attackInfo.reservedTroopBudget) {
                this->sortAttackInfoTribeIDArrayBasedOn(param_1, 1000, 10000, Map::Units::STBT_0x417);
                this->applyTribeBehaviorTypes(Map::Units::STBT_0x3f6, Map::Units::STBT_1, 0, 10);
            }
            this->sortAttackInfoTribeIDArrayBasedOn(param_1, 1000, 10000, Map::Units::STBT_0x41e);
            this->applyTribeBehaviorTypes(Map::Units::STBT_0x41e, Map::Units::STBT_1, 10, 40);
        }

    }
}
}
