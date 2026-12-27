#include "../TroopValueState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Enums/AttackWaveState.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"

#include "OpenSHC/Globals/DAT_AttackInfoDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051DA10
        // FUNCTION: STRONGHOLDCRUSADER 0x0051D690
        void TroopValueState::advanceAttackWaveStaging(int attackID)
        {
            DAT_TroopValueState.attackInfo.attackAlarmPlayed = FALSE;
            DAT_TroopValueState.attackInfo.attackWaveStates[attackID] = Map::Enums::AWS_PREPARING_SIEGE;
            DAT_TroopValueState.attackInfo.attackWaveTicker[attackID] = 0;
            DAT_GameState.nof_fpoints_locationFinder();
            ++DAT_TroopValueState.attackInfo.attackStageCounter;
            this->sortAttackInfoTribeIDArrayBasedOn(attackID, 2, 100000, Map::Units::STBT_0x3fb);
            this->applyTribeBehaviorTypes(Map::Units::STBT_0x3fe, Map::Units::STBT_5, 0, 50);
            if (DAT_TroopValueState.attackInfo.casDis
                >= DAT_AttackInfoDefinedData.AICasDisThreshold[DAT_TroopValueState.attackInfo.attacker]) {
                this->sortAttackInfoTribeIDArrayBasedOn(attackID, 1000, 10000, Map::Units::STBT_5);
                this->applyTribeBehaviorTypes(Map::Units::STBT_5, Map::Units::STBT_1, 0, 40);
            }
        }

    }
}
}
