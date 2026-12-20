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

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051BDB0
        // FUNCTION: STRONGHOLDCRUSADER 0x0051BA30
        void TroopValueState::placeTunnelForEveryTunneler(int attackWave)
        {
            int _playerID = (char)DAT_TroopValueState.attackInfo.attackWavePlayerIDArray[attackWave];
            int _nTunnelers = 0;
            if (!_playerID) {
                _playerID = 2;
            }
            if (DAT_GameCore.gameMode_2 == Game::GM_CUSTOM_MAP
                && DAT_MapPropertiesState.SEC_U3_MapType2_1 == Map::MT_SIEGE) {
                _playerID = 2;
            }
            for (int unitID = 1; unitID < DAT_UnitsState.maxUnitCount; ++unitID) {
                if (DAT_UnitsState.units[unitID].logicalState == Map::Units::ULS_NORMAL
                    && DAT_UnitsState.units[unitID].owner == _playerID && !DAT_UnitsState.units[unitID].dying
                    && DAT_UnitsState.units[unitID].unitType == Map::Units::UT_TUNNELER) {
                    _nTunnelers++;
                }
            }
            int _tribeID = 1;
            DAT_TroopValueState.attackInfo.tribeIDArraySize = 0;
            for (; _tribeID < OPENSHC_MAX_TRIBES; ++_tribeID) {
                if (DAT_TribesState.tribes[_tribeID].tribeState && DAT_TribesState.tribes[_tribeID].owner == _playerID
                    && DAT_TribesState.tribes[_tribeID].attackWave == attackWave
                    && DAT_TribesState.tribes[_tribeID].tribeType == AI::Tribes::AITT_TUNNELERS) {
                    DAT_TroopValueState.attackInfo.tribeIDArray[DAT_TroopValueState.attackInfo.tribeIDArraySize]
                        = _tribeID;
                    DAT_TroopValueState.attackInfo.tribeIDArraySize++;
                }
            }
            if (!DAT_TroopValueState.attackInfo.tribeIDArraySize) {
                return;
            }
            for (int i = 0; i < DAT_TroopValueState.attackInfo.tribeIDArraySize; ++i) {
                _tribeID = DAT_TroopValueState.attackInfo.tribeIDArray[i];
                while (DAT_TribesState.tribes[_tribeID].size) {
                    DAT_TribesState.popUnitFromTribe(_tribeID);
                }
            }
            // The new tribes copy their wave and counter from the last tunneler tribe emptied above.
            int unitID = 0;
            for (int n = 0; n < _nTunnelers; ++n) {
                int const _tribe = DAT_TribesState.createTribe(_playerID, 0);
                DAT_TribesState.tribes[_tribe].tribeType = AI::Tribes::AITT_TUNNELERS;
                DAT_TribesState.tribes[_tribe].tribeBehaviorType = Map::Units::STBT_0x415;
                DAT_TribesState.tribes[_tribe].attackWave = DAT_TribesState.tribes[_tribeID].attackWave;
                DAT_TribesState.tribes[_tribe].assignedAttackStage
                    = DAT_TribesState.tribes[_tribeID].assignedAttackStage;
                if (unitID >= DAT_UnitsState.maxUnitCount) {
                    return;
                }
                while (!(DAT_UnitsState.units[unitID].logicalState == Map::Units::ULS_NORMAL
                    && DAT_UnitsState.units[unitID].owner == _playerID && !DAT_UnitsState.units[unitID].dying
                    && DAT_UnitsState.units[unitID].unitType == Map::Units::UT_TUNNELER
                    && !DAT_UnitsState.units[unitID].tribeID)) {
                    ++unitID;
                    if (unitID >= DAT_UnitsState.maxUnitCount) {
                        return;
                    }
                }
                DAT_TribesState.addUnitToTribe(unitID, _tribe);
                unitID++;
                if (unitID >= DAT_UnitsState.maxUnitCount) {
                    return;
                }
                this->placeTunnelEntrances(_tribe);
            }
        }

    }
}
}
