#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/AI/Tribes/AITribeIndex.hpp"
#include "OpenSHC/AI/Tribes/AITribeType.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/Map/Units/SomeTribeBehaviorType.hpp"
#include "OpenSHC/Map/Units/UnitInstructionType.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::Map::Units::UnitInstructionType;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CF3D0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CF180
    void AICState::useAITribe_0xe_toPlaceTunnels(int playerID)
    {
        if (DAT_GameState.playerDataArray[playerID].aiType == OpenSHC::AI::AIT_NULL)
            return;
        int const aiTribeID
            = DAT_GameState.playerDataArray[playerID].aiTribeIDs[OpenSHC::AI::Tribes::AITI_BREACH_BASIC_04_01];
        if (aiTribeID == 0)
            return;
        if (DAT_TribesState.tribes[aiTribeID].uid
            != DAT_GameState.playerDataArray[playerID].aiTribeUIDs[OpenSHC::AI::Tribes::AITI_BREACH_BASIC_04_01])
            return;
        for (int countdown = DAT_TribesState.tribes[aiTribeID].size;
            DAT_TribesState.tribes[aiTribeID].size != 0 && countdown > 0;) {

            int const unitID = DAT_TribesState.popUnitFromTribe(aiTribeID);
            // Yes this line has to be right here for the code to match.
            countdown--;

            int const tribeID = DAT_TribesState.createTribeForPlayer(playerID);

            DAT_TribesState.tribes[tribeID].attackWave = DAT_GameState.playerDataArray[playerID].currentAttackWave;

            DAT_TribesState.tribes[tribeID].tribeType = OpenSHC::AI::Tribes::AITT_TUNNELERS;

            DAT_TribesState.tribes[tribeID].tribeBehaviorType = OpenSHC::Map::Units::STBT_0x415;

            DAT_TribesState.addUnitToTribe(unitID, tribeID);

            DAT_TroopValueState.placeSiegeTentOrTunnelAtSuitableLocationAndAssignEngineers(
                tribeID, OpenSHC::Map::M_MAPPER_TUNNEL_CONSTRUCTION, ASSD_TUNNEL, (UnitInstructionType)21);
        }
    }

}
}
