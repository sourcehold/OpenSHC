#include "../AICState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/AI/AIVUnitType.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::AI::AIVUnitType;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D46F0
    // FUNCTION: STRONGHOLDCRUSADER 0x004D4340
    void AICState::sendWallPatrolUnitTribesToAIVLocations(int playerID)
    {
        int const aiType = DAT_GameState.playerDataArray[playerID].aiType;
        if (aiType == OpenSHC::AI::AIT_NULL) {
            return;
        }

        int const aicIndex = aiType - 1;
        BOOLEnum const enclosed = DAT_GameState.checkKeepEnclosed(playerID);

        for (int i = 0; i < countof(DAT_SkirmishDefinedData.MaxAIVLocationForPatrolUnits); ++i) {
            // Starts here, not in the header of its for loop: there it loses the match.
            int j = 0;
            int const count = DAT_GameState.playerDataArray[playerID].aivUnitLocationSlotLocationCount
                                  [DAT_SkirmishDefinedData.MaxAIVLocationForPatrolUnits[i].aivUnitType];
            int groups = count;
            if (count > this->aics[aicIndex].defWallPatrolGroups) {
                groups = this->aics[aicIndex].defWallPatrolGroups;
            }
            if (groups <= 0) {
                continue;
            }

            int stepSize = count / groups;
            if (stepSize <= 0) {
                stepSize = 1;
            }

            for (; j < groups; ++j) {
                int const tribeID
                    = DAT_GameState.playerDataArray[playerID]
                          .aiTribeIDs[DAT_SkirmishDefinedData.MaxAIVLocationForPatrolUnits[i].tribeArrayOffset + j];
                if (tribeID == 0) {
                    continue;
                }
                if (DAT_TribesState.tribes[tribeID].uid
                    != DAT_GameState.playerDataArray[playerID]
                        .aiTribeUIDs[DAT_SkirmishDefinedData.MaxAIVLocationForPatrolUnits[i].tribeArrayOffset + j]) {
                    continue;
                }

                int const slot
                    = (DAT_GameState.playerDataArray[playerID].defWallPatrolRallyTimeHits + j * stepSize) % count;
                if (DAT_GameState.playerDataArray[playerID].aiNervousActionsTracker > 0 && !enclosed) {
                    this->sendUnitsToCampfire(tribeID, playerID);
                } else {
                    this->sendTribeToAIVLocationSlot(tribeID,
                        (AIVUnitType)DAT_SkirmishDefinedData.MaxAIVLocationForPatrolUnits[i].aivUnitType, slot);
                }

                if (DAT_GameState.playerDataArray[playerID].aiNervousActionsTracker > 0 && !enclosed) {
                    DAT_TribesState.tribes[tribeID].unitStance = OpenSHC::Map::Units::Behavior::USE_DEFENSIVE;
                } else {
                    DAT_TribesState.tribes[tribeID].unitStance = OpenSHC::Map::Units::Behavior::USE_AGGRESSIVE;
                }
            }
        }
    }

}
}
