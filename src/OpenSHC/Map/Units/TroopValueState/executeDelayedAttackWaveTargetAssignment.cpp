#include "../TroopValueState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/Enums/AttackWaveState.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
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

        // FUNCTION: STRONGHOLDCRUSADER 0x00520CD0
        void TroopValueState::executeDelayedAttackWaveTargetAssignment(int attackID)
        {
            int _playerID = DAT_TroopValueState::instance.attackInfo.attackWavePlayerIDArray[attackID];
            if ((DAT_GameCore::instance.gameMode_2 == Game::GM_BUILDERUnk)
                && (DAT_MapPropertiesState::instance.SEC_U3_MapType2_1 == Map::MT_SIEGE)) {
                _playerID = 2;
            }
            DAT_TroopValueState::instance.attackInfo.delayedWaveAssignmentCount
                = DAT_TroopValueState::instance.attackInfo.delayedWaveAssignmentCount + 1;
            BOOLEnum _canReachSignpostZone = MACRO_CALL_MEMBER(Game::GameStateStructures_Func::canKeepReachSignpostZone,
                DAT_GameState::ptr)(DAT_GameSynchronyState::instance.currentPlayerSlotID, _playerID, attackID);
            if (!_canReachSignpostZone) {
                DAT_TroopValueState::instance.attackInfo.value3Array01[attackID] = Map::Enums::AWS_ASSIGNING_TARGETS;
                DAT_TroopValueState::instance.attackInfo.attackWaveTicker[attackID] = 0;
                return;
            }
            DAT_TroopValueState::instance.attackInfo.attackWaveTicker[attackID]
                = DAT_TroopValueState::instance.attackInfo.attackWaveTicker[attackID] + 1;
            if (400 <= DAT_TroopValueState::instance.attackInfo.attackWaveTicker[attackID]) {
                DAT_TroopValueState::instance.attackInfo.attackWaveTicker[attackID] = 0;
                DAT_TroopValueState::instance.attackInfo.someCounter1
                    = DAT_TroopValueState::instance.attackInfo.someCounter1 + 1;
                MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::aiRecomputeAttacks, this)(
                    DAT_TroopValueState::instance.attackInfo.attackWaveSignpostShorts[attackID]++, attackID);
                MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::sortAttackInfoTribeIDArrayBasedOn, this)(
                    attackID, 1000, 10000, Map::Units::STBT_0x41b);
                MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::applyTribeBehaviorTypes, this)(
                    Map::Units::STBT_0x41b, Map::Units::STBT_1, 50, 50);
                MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::sortAttackInfoTribeIDArrayBasedOn, this)(
                    attackID, 1000, 10000, Map::Units::STBT_0x418);
                MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::applyTribeBehaviorTypes, this)(
                    Map::Units::STBT_0x418, Map::Units::STBT_1, 20, 70);
                if ((DAT_TroopValueState::instance.attackInfo.people3)
                    && (10 <= DAT_TroopValueState::instance.attackInfo.attackTribeCount)) {
                    MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::sortAttackInfoTribeIDArrayBasedOn, this)(
                        attackID, 1, DAT_TroopValueState::instance.attackInfo.people3, Map::Units::STBT_0x3fb);
                    MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::applyTribeBehaviorTypes, this)(
                        Map::Units::STBT_0x3fb, Map::Units::STBT_1, 5, 15);
                }
                if (DAT_TroopValueState::instance.attackInfo.lord2) {
                    MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::sortAttackInfoTribeIDArrayBasedOn, this)(
                        attackID, DAT_TroopValueState::instance.attackInfo.maxLordAttackTribes, 1000,
                        Map::Units::STBT_0x3fd);
                    MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::assignBehaviorTypeToNearbyTribes, this)(
                        Map::Units::STBT_0x3fd, 1, 0, 5);
                }
                if (DAT_TroopValueState::instance.attackInfo.high3) {
                    MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::sortAttackInfoTribeIDArrayBasedOn, this)(
                        attackID, DAT_TroopValueState::instance.attackInfo.high3, 10000, Map::Units::STBT_0x3f8);
                    MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::applyTribeBehaviorTypes, this)(
                        Map::Units::STBT_0x3f8, Map::Units::STBT_1, 20, 10);
                }
                if (DAT_TroopValueState::instance.attackInfo.arch3) {
                    MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::sortAttackInfoTribeIDArrayBasedOn, this)(
                        attackID, DAT_TroopValueState::instance.attackInfo.arch3, 10000, Map::Units::STBT_0x3f9);
                    MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::applyTribeBehaviorTypes, this)(
                        Map::Units::STBT_0x3f9, Map::Units::STBT_1, 20, 10);
                }
                if (DAT_TroopValueState::instance.attackInfo.people3) {
                    MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::sortAttackInfoTribeIDArrayBasedOn, this)(
                        attackID, 2, DAT_TroopValueState::instance.attackInfo.people3, Map::Units::STBT_0x3fb);
                    MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::applyTribeBehaviorTypes, this)(
                        Map::Units::STBT_0x3fb, Map::Units::STBT_1, 0, 10);
                }
                int tribeSizeSumLimit = DAT_TroopValueState::instance.attackInfo.playerInfo[_playerID - 1].town3;
                if (tribeSizeSumLimit) {
                    MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::sortAttackInfoTribeIDArrayBasedOn, this)(
                        attackID, 1, tribeSizeSumLimit, Map::Units::STBT_0x3f5);
                    MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::applyTribeBehaviorTypes, this)(
                        Map::Units::STBT_0x3f5, Map::Units::STBT_1, 20, 10);
                }
                MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::sortAttackInfoTribeIDArrayBasedOn, this)(
                    attackID, 1000, 10000, Map::Units::STBT_0x411);
                MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::assignBehaviorTypeAndLinkSupportTribe, this)(
                    attackID, _playerID, Map::Units::STBT_0x411, 0, 10);
                MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::sortAttackInfoTribeIDArrayBasedOn, this)(
                    attackID, 1000, 10000, Map::Units::STBT_7);
                MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::applyTribeBehaviorTypes, this)(
                    Map::Units::STBT_7, Map::Units::STBT_1, 0, 5);
                MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::sortAttackInfoTribeIDArrayBasedOn, this)(
                    attackID, 1000, 10000, Map::Units::STBT_0x416);
                MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::applyTribeBehaviorTypes, this)(
                    Map::Units::STBT_0x416, Map::Units::STBT_1, 0, 5);
            }
        }

    }
}
}
