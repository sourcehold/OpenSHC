#include "../TroopValueState.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"
#include "OpenSHC/Map/Units/TroopValueStateConstants.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051D3A0
        // FUNCTION: STRONGHOLDCRUSADER 0x0051D020
        void TroopValueState::trySendKnightTribeToAttack()
        {
            int const playerID = DAT_TroopValueState.attackInfo.attackingPlayerID;
            if (DAT_TroopValueState.attackInfo.knightTribeCount <= 0
                || DAT_TroopValueState.attackInfo.attackInfoTickWrapCount < ETAD_KNIGHTS
                || (DAT_TroopValueState.attackInfo.attackInfoTickWrapCount < ETAD_KNIGHTS_WITHOUT_SIEGE
                    && DAT_GameState.playerDataArray[playerID].previousSiegeWeaponsCount <= 0)
                || (SEC_RNG.currentNumber2 & 7)) {
                return;
            }
            int const siegeWeaponsCount = DAT_GameState.playerDataArray[playerID].previousSiegeWeaponsCount;
            --DAT_TroopValueState.attackInfo.knightTribeCount;
            int const tribeID
                = DAT_TroopValueState.attackInfo.knightTribeArray[DAT_TroopValueState.attackInfo.knightTribeCount];
            DAT_TribesState.tribes[tribeID].unitStance = Map::Units::Behavior::USE_AGGRESSIVE;
            int unitID;
            if (siegeWeaponsCount) {
                unitID = DAT_UnitsState.findActiveSiegeEngineForTribe(playerID);
            } else {
                unitID = DAT_UnitsState.getLivingSelectableUnit(playerID);
            }
            DAT_TribesState.giveTribeMoveInstruction(tribeID, DAT_UnitsState.units[unitID].x,
                DAT_UnitsState.units[unitID].y, 0, 0, Map::Units::Instructions::UMSE_0);
        }

    }
}
}
