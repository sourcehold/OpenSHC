#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/AI/Tribes/AITribeIndex.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CE720
    // FUNCTION: STRONGHOLDCRUSADER 0x004CE4D0
    void AICState::aiRetreatUnits(int playerID)
    {
        if (DAT_GameState.playerDataArray[playerID].aiType == OpenSHC::AI::AIT_NULL)
            return;

        for (int i = 0; i < countof(DAT_SkirmishDefinedData.MaxAttackTribes1); i++) {
            int tribeType = DAT_SkirmishDefinedData.MaxAttackTribes1[i].tribeType;
            int tribeCount = DAT_SkirmishDefinedData.MaxAttackTribes1[i].tribeCount;
            for (int j = 0; j < tribeCount; j++) {
                int tribeID = DAT_GameState.playerDataArray[playerID].aiTribeIDs[tribeType + j];
                if (tribeID == 0)
                    continue;
                if (DAT_TribesState.tribes[tribeID].uid
                    != DAT_GameState.playerDataArray[playerID].aiTribeUIDs[j + tribeType])
                    continue;

                DAT_TribesState.tribes[tribeID].unitStance = OpenSHC::Map::Units::Behavior::USE_AGGRESSIVE;
                if (tribeType == OpenSHC::AI::Tribes::AITI_BREACH_10_01)
                    this->sendUnitsToCampfire(tribeID, playerID);
                else if (tribeType == OpenSHC::AI::Tribes::AITI_BREACH_BASIC_03_01)
                    this->sendUnitsToCampfire(tribeID, playerID);
                else if (DAT_TribesState.selectionContainsHorses(tribeID))
                    this->sendUnitsToCampfire(tribeID, playerID);
                else
                    this->sendUnitsToKeep(tribeID, playerID);
            }
        }
    }
}
}
