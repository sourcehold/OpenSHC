#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051DAB0
        // FUNCTION: STRONGHOLDCRUSADER 0x0051D730
        void TroopValueState::updateActiveAttackWaveState(int attackWave)
        {
            int playerID = DAT_TroopValueState.attackInfo.attackWavePlayerIDArray[attackWave];
            if (DAT_GameCore.gameMode_2 == Game::GM_CUSTOM_MAP
                && DAT_MapPropertiesState.SEC_U3_MapType2_1 == Map::MT_SIEGE) {
                playerID = 2;
            }
            int const ticker = DAT_TroopValueState.attackInfo.attackWaveTicker[attackWave];
            int const nextTicker = ticker + 1;
            DAT_TroopValueState.attackInfo.attackWaveTicker[attackWave] = nextTicker;
            if (0 < ticker) {
                if (100 < nextTicker) {
                    DAT_TribesState.applyTribeBehaviorType(attackWave, Map::Units::STBT_0x400);
                }
                if (1000 < DAT_TroopValueState.attackInfo.attackWaveTicker[attackWave]) {
                    DAT_TroopValueState.attackInfo.attackWaveTicker[attackWave] = 0;
                }
                return;
            }
            ++DAT_TroopValueState.attackInfo.attackStageCounter;
            DAT_BuildingsState.removeSiegeBuildings(attackWave, playerID);
            this->exitSiegeEquipmentForWave(attackWave);
            this->sortAttackInfoTribeIDArrayBasedOn(attackWave, 1000, 10000, Map::Units::STBT_0x3ff);
            this->applyTribeBehaviorTypes(Map::Units::STBT_0x3ff, Map::Units::STBT_1, 0, 10);
        }

    }
}
}
