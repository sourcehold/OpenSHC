#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/Map/Units/Instructions/UnitMatchSpeedEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CECA0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CEA50
    void AICState::retreatAttackTribesToDefensePoint(int playerID)
    {
        if (DAT_GameState.playerDataArray[playerID].aiType == OpenSHC::AI::AIT_NULL)
            return;
        if (DAT_GameState.playerDataArray[playerID].defenseRetreatTile == 0)
            return;

        for (int i = 0; i < 11; i++) {
            int const tribeType = DAT_SkirmishDefinedData.MaxAttackTribes1[i].tribeType;
            int const tribeCount = DAT_SkirmishDefinedData.MaxAttackTribes1[i].tribeCount;
            for (int j = 0; j < tribeCount; j++) {
                int const tribeID = DAT_GameState.playerDataArray[playerID].aiTribeIDs[tribeType + j];
                if (tribeID == 0)
                    continue;
                if (DAT_TribesState.tribes[tribeID].uid
                    != DAT_GameState.playerDataArray[playerID].aiTribeUIDs[j + tribeType])
                    continue;

                int const x = DAT_GameState.playerDataArray[playerID].defenseRetreatX;
                DAT_TribesState.tribes[tribeID].unitStance = OpenSHC::Map::Units::Behavior::USE_DEFENSIVE;
                int const y = DAT_GameState.playerDataArray[playerID].defenseRetreatY;
                uint const result = DAT_TribesState.giveTribeMoveInstruction(
                    tribeID, x, y, 0, 0, OpenSHC::Map::Units::Instructions::UMSE_0);
                if (result == 0)
                    DAT_TribesState.removeAllTribeUnits(tribeID);
            }
        }
    }

}
}
