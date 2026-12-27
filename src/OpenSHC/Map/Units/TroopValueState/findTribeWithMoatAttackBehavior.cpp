#include "../TroopValueState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        using WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0051ACA0
        // FUNCTION: STRONGHOLDCRUSADER 0x0051A920
        BOOLEnum TroopValueState::findTribeWithMoatAttackBehavior()
        {
            for (int tribeID = 1; tribeID < countof(DAT_TribesState.tribes); ++tribeID) {
                if (DAT_TribesState.tribes[tribeID].tribeState == 0) {
                    continue;
                }
                BOOLEnum const fullIDIsMinus1 = DAT_GameState.isNonHumanPlayer(DAT_TribesState.tribes[tribeID].owner);
                if (fullIDIsMinus1 && DAT_TribesState.tribes[tribeID].tribeBehaviorType == Map::Units::STBT_0x3f7) {
                    this->x = DAT_TribesState.tribes[tribeID].targetX;
                    this->y = DAT_TribesState.tribes[tribeID].targetY;
                    DAT_TroopValueState.attackInfo.moatAttackTribeID = tribeID;
                    return TRUE;
                }
            }
            return FALSE;
        }

    }
}
}
