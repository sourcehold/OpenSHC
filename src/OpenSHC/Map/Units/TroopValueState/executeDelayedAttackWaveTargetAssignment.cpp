#include "../TroopValueState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/Enums/AttackWaveState.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using Game::GameMode2;
        using Map::MapType2;
        using Map::Units::SomeTribeBehaviorType;
        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00521050
        // FUNCTION: STRONGHOLDCRUSADER 0x00520CD0
        void TroopValueState::executeDelayedAttackWaveTargetAssignment(int attackID)
        {
            int _playerID = DAT_TroopValueState.attackInfo.attackWavePlayerIDArray[attackID];
            if ((DAT_GameCore.gameMode_2 == Game::GM_CUSTOM_MAP)
                && (DAT_MapPropertiesState.SEC_U3_MapType2_1 == Map::MT_SIEGE)) {
                _playerID = 2;
            }
            DAT_TroopValueState.attackInfo.delayedWaveAssignmentCount++;
            BOOLEnum _canReachSignpostZone = DAT_GameState.canKeepReachSignpostZone(
                DAT_GameSynchronyState.currentPlayerSlotID, _playerID, attackID);
            if (!_canReachSignpostZone) {
                DAT_TroopValueState.attackInfo.attackWaveStates[attackID] = Map::Enums::AWS_ASSIGNING_TARGETS;
                DAT_TroopValueState.attackInfo.attackWaveTicker[attackID] = 0;
                return;
            }
            DAT_TroopValueState.attackInfo.attackWaveTicker[attackID]++;
            if (AWTM_DELAYED_REASSIGN_TICKS <= DAT_TroopValueState.attackInfo.attackWaveTicker[attackID]) {
                DAT_TroopValueState.attackInfo.attackWaveTicker[attackID] = 0;
                DAT_TroopValueState.attackInfo.attackStageCounter++;
                this->aiRecomputeAttacks(DAT_TroopValueState.attackInfo.attackWaveSignpostShorts[attackID]++, attackID);
                this->sortAttackInfoTribeIDArrayBasedOn(attackID, 1000, 10000, Map::Units::STBT_0x41b);
                this->applyTribeBehaviorTypes(Map::Units::STBT_0x41b, Map::Units::STBT_1, 50, 50);
                this->sortAttackInfoTribeIDArrayBasedOn(attackID, 1000, 10000, Map::Units::STBT_0x418);
                this->applyTribeBehaviorTypes(Map::Units::STBT_0x418, Map::Units::STBT_1, 20, 70);
                if ((DAT_TroopValueState.attackInfo.people3)
                    && (AWRL_DELAYED_PEOPLE_ATTACK_MIN_TRIBES <= DAT_TroopValueState.attackInfo.attackTribeCount)) {
                    this->sortAttackInfoTribeIDArrayBasedOn(
                        attackID, 1, DAT_TroopValueState.attackInfo.people3, Map::Units::STBT_0x3fb);
                    this->applyTribeBehaviorTypes(Map::Units::STBT_0x3fb, Map::Units::STBT_1, 5, 15);
                }
                if (DAT_TroopValueState.attackInfo.lord2) {
                    this->sortAttackInfoTribeIDArrayBasedOn(
                        attackID, DAT_TroopValueState.attackInfo.maxLordAttackTribes, 1000, Map::Units::STBT_0x3fd);
                    this->assignBehaviorTypeToNearbyTribes(Map::Units::STBT_0x3fd, 1, 0, 5);
                }
                if (DAT_TroopValueState.attackInfo.high3) {
                    this->sortAttackInfoTribeIDArrayBasedOn(
                        attackID, DAT_TroopValueState.attackInfo.high3, 10000, Map::Units::STBT_0x3f8);
                    this->applyTribeBehaviorTypes(Map::Units::STBT_0x3f8, Map::Units::STBT_1, 20, 10);
                }
                if (DAT_TroopValueState.attackInfo.arch3) {
                    this->sortAttackInfoTribeIDArrayBasedOn(
                        attackID, DAT_TroopValueState.attackInfo.arch3, 10000, Map::Units::STBT_0x3f9);
                    this->applyTribeBehaviorTypes(Map::Units::STBT_0x3f9, Map::Units::STBT_1, 20, 10);
                }
                if (DAT_TroopValueState.attackInfo.people3) {
                    this->sortAttackInfoTribeIDArrayBasedOn(
                        attackID, 2, DAT_TroopValueState.attackInfo.people3, Map::Units::STBT_0x3fb);
                    this->applyTribeBehaviorTypes(Map::Units::STBT_0x3fb, Map::Units::STBT_1, 0, 10);
                }
                int tribeSizeSumLimit = DAT_TroopValueState.attackInfo.playerInfo[_playerID - 1].town3;
                if (tribeSizeSumLimit) {
                    this->sortAttackInfoTribeIDArrayBasedOn(attackID, 1, tribeSizeSumLimit, Map::Units::STBT_0x3f5);
                    this->applyTribeBehaviorTypes(Map::Units::STBT_0x3f5, Map::Units::STBT_1, 20, 10);
                }
                this->sortAttackInfoTribeIDArrayBasedOn(attackID, 1000, 10000, Map::Units::STBT_0x411);
                this->assignBehaviorTypeAndLinkSupportTribe(attackID, _playerID, Map::Units::STBT_0x411, 0, 10);
                this->sortAttackInfoTribeIDArrayBasedOn(attackID, 1000, 10000, Map::Units::STBT_7);
                this->applyTribeBehaviorTypes(Map::Units::STBT_7, Map::Units::STBT_1, 0, 5);
                this->sortAttackInfoTribeIDArrayBasedOn(attackID, 1000, 10000, Map::Units::STBT_0x416);
                this->applyTribeBehaviorTypes(Map::Units::STBT_0x416, Map::Units::STBT_1, 0, 5);
            }
        }

    }
}
}
