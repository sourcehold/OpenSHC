#include "../AICState.func.hpp"

#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_SkirmishDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"

namespace OpenSHC {
namespace AI {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CD200
    // FUNCTION: STRONGHOLDCRUSADER 0x004CCFB0
    int AICState::checksAndGenerateAITribesForPlayerIfNotExisting(int playerID, int maxAmount, BOOLEnum checkOnly)
    {
        int offset = 0;
        int const baseOffset = DAT_SkirmishDefinedData.AITribeIDOffsetForAIVUnitType[1];
        for (; offset < maxAmount; offset++) {
            if (offset >= 10) {
                return 0;
            }
            int const tribeID = DAT_GameState.playerDataArray[playerID].aiTribeIDs[baseOffset + offset];
            if (tribeID == 0
                || DAT_TribesState.tribes[tribeID].uid
                    != DAT_GameState.playerDataArray[playerID].aiTribeUIDs[baseOffset + offset]) {
                if (checkOnly) {
                    return 1;
                }
                int const newTribeID = DAT_TribesState.createTribeForPlayer(playerID);
                DAT_GameState.playerDataArray[playerID].aiTribeIDs[baseOffset + offset] = newTribeID;
                DAT_GameState.playerDataArray[playerID].aiTribeUIDs[baseOffset + offset]
                    = DAT_TribesState.tribes[newTribeID].uid;
                return newTribeID;
            }
        }
        return 0;
    }

}
}
