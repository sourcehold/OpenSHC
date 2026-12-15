#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Map/Units/UnitType.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using AI::Tribes::AITribeType;
        using Game::GameMode2;
        using Map::MapType2;
        using Map::Units::SomeTribeBehaviorType;
        using Map::Units::UnitLogicState;
        using Map::Units::UnitType;

        // FUNCTION: STRONGHOLDCRUSADER 0x0051BA30
        void TroopValueState::placeTunnelForEveryTunneler(int attackWave)
        {
            int _playerID = (char)DAT_TroopValueState::instance.attackInfo.attackWavePlayerIDArray[attackWave];
            int _nTunnelers = 0;
            if (!_playerID) {
                _playerID = 2;
            }
            if (DAT_GameCore::instance.gameMode_2 == Game::GM_BUILDERUnk
                && DAT_MapPropertiesState::instance.SEC_U3_MapType2_1 == Map::MT_SIEGE) {
                _playerID = 2;
            }
            for (int unitID = 1; unitID < DAT_UnitsState::instance.maxUnitCount; ++unitID) {
                if (DAT_UnitsState::instance.units[unitID].logicalState == Map::Units::ULS_NORMAL
                    && DAT_UnitsState::instance.units[unitID].owner == _playerID
                    && !DAT_UnitsState::instance.units[unitID].dying
                    && DAT_UnitsState::instance.units[unitID].unitType == Map::Units::UT_TUNNELER) {
                    _nTunnelers++;
                }
            }
            int _tribeID = 1;
            DAT_TroopValueState::instance.attackInfo.tribeIDArraySize = 0;
            for (; _tribeID < 1250; ++_tribeID) {
                if (DAT_TribesState::instance.tribes[_tribeID].tribeState
                    && DAT_TribesState::instance.tribes[_tribeID].owner == _playerID
                    && DAT_TribesState::instance.tribes[_tribeID].attackWave == attackWave
                    && DAT_TribesState::instance.tribes[_tribeID].tribeType == AI::Tribes::AITT_TUNNELERS) {
                    DAT_TroopValueState::instance.attackInfo
                        .tribeIDArray[DAT_TroopValueState::instance.attackInfo.tribeIDArraySize] = _tribeID;
                    DAT_TroopValueState::instance.attackInfo.tribeIDArraySize
                        = DAT_TroopValueState::instance.attackInfo.tribeIDArraySize + 1;
                }
            }
            if (!DAT_TroopValueState::instance.attackInfo.tribeIDArraySize) {
                return;
            }
            for (int i = 0; i < DAT_TroopValueState::instance.attackInfo.tribeIDArraySize; ++i) {
                _tribeID = DAT_TroopValueState::instance.attackInfo.tribeIDArray[i];
                for (; DAT_TribesState::instance.tribes[_tribeID].size;) {
                    MACRO_CALL_MEMBER(Map::Units::TribesState_Func::popUnitFromTribe, DAT_TribesState::ptr)(_tribeID);
                }
            }
            // The new tribes copy their wave and counter from the last tunneler tribe emptied above.
            int unitID = 0;
            for (int n = 0; n < _nTunnelers; ++n) {
                int const _tribe
                    = MACRO_CALL_MEMBER(Map::Units::TribesState_Func::createTribe, DAT_TribesState::ptr)(_playerID, 0);
                DAT_TribesState::instance.tribes[_tribe].tribeType = AI::Tribes::AITT_TUNNELERS;
                DAT_TribesState::instance.tribes[_tribe].tribeBehaviorType = Map::Units::STBT_0x415;
                DAT_TribesState::instance.tribes[_tribe].attackWave
                    = DAT_TribesState::instance.tribes[_tribeID].attackWave;
                DAT_TribesState::instance.tribes[_tribe].attackInfo_someCounter1
                    = DAT_TribesState::instance.tribes[_tribeID].attackInfo_someCounter1;
                if (unitID >= DAT_UnitsState::instance.maxUnitCount) {
                    return;
                }
                for (; !(DAT_UnitsState::instance.units[unitID].logicalState == Map::Units::ULS_NORMAL
                         && DAT_UnitsState::instance.units[unitID].owner == _playerID
                         && !DAT_UnitsState::instance.units[unitID].dying
                         && DAT_UnitsState::instance.units[unitID].unitType == Map::Units::UT_TUNNELER
                         && !DAT_UnitsState::instance.units[unitID].tribeID);) {
                    ++unitID;
                    if (unitID >= DAT_UnitsState::instance.maxUnitCount) {
                        return;
                    }
                }
                MACRO_CALL_MEMBER(Map::Units::TribesState_Func::addUnitToTribe, DAT_TribesState::ptr)(unitID, _tribe);
                unitID++;
                if (unitID >= DAT_UnitsState::instance.maxUnitCount) {
                    return;
                }
                MACRO_CALL_MEMBER(Map::Units::TroopValueState_Func::placeTunnelEntrances, this)(_tribe);
            }
        }

    }
}
}
