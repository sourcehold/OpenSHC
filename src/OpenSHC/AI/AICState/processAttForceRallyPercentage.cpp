#include "../AICState.func.hpp"

#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AIType.hpp"
#include "OpenSHC/AI/AITypeInt.hpp"
#include "OpenSHC/AI/Tribes/AITribeIndex.hpp"
#include "OpenSHC/Map/Units/Behavior/UnitStanceEnum.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::AI::AIType;
    using OpenSHC::AI::AITypeInt;
    using OpenSHC::Map::Units::Behavior::UnitStanceEnum;
    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CF0F0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CEEA0
    BOOLEnum AICState::processAttForceRallyPercentage(int playerID)
    {
        AITypeInt const aiType = DAT_GameState.playerDataArray[playerID].aiType;
        if (aiType == OpenSHC::AI::AIT_NULL) {
            return FALSE;
        }

        int const aicIndex = aiType - 1;
        int tribeTotal = 0;
        int notReallyMoving = 0;

        for (int i = 0; i < 11; i++) {
            int const tribeIndex = DAT_SkirmishDefinedData.MaxAttackTribes1[i].tribeType;
            int const tribeCount = DAT_SkirmishDefinedData.MaxAttackTribes1[i].tribeCount;
            if (tribeIndex == OpenSHC::AI::Tribes::AITI_BREACH_BASIC_07_01
                || tribeIndex == OpenSHC::AI::Tribes::AITI_BREACH_10_01
                || tribeIndex == OpenSHC::AI::Tribes::AITI_BREACH_BASIC_05_01) {
                continue;
            }

            for (int j = 0; j < tribeCount; j++) {
                int const tribeID = DAT_GameState.playerDataArray[playerID].aiTribeIDs[tribeIndex + j];
                if (tribeID == 0) {
                    continue;
                }
                if (DAT_TribesState.tribes[tribeID].uid
                    != DAT_GameState.playerDataArray[playerID].aiTribeUIDs[tribeIndex + j]) {
                    continue;
                }

                tribeTotal++;
                if (DAT_TribesState.tribes[tribeID].percentageMoving < ATAP_RALLIED_BELOW) {
                    notReallyMoving++;
                }
                DAT_TribesState.tribes[tribeID].unitStance = OpenSHC::Map::Units::Behavior::USE_STAND_GROUND;
            }
        }

        if (tribeTotal <= 0) {
            return FALSE;
        }

        return notReallyMoving * 100 / tribeTotal >= this->aics[aicIndex].AttForceRallyPercentage;
    }

}
}
