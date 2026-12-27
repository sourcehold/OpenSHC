#include "../AICState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/AI/AITypeA.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_AIVState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CB4E0
    // FUNCTION: STRONGHOLDCRUSADER 0x004CB290
    BOOLEnum AICState::aiShouldBuildWoodcutter(int playerID)
    {
        if (DAT_AIVState.mapExtraInfo.totalWoodAvailable <= 0)
            return FALSE;
        int aiType = DAT_GameState.playerDataArray[playerID].aiType;
        if (aiType == AITA_NULL)
            return FALSE;
        int aicIndex = aiType - 1;
        if (this->aics[aicIndex].populationPerWoodcutter <= 0)
            return FALSE;

        int count = DAT_BuildingsState.countBuildingsForPlayer(playerID, Map::Buildings::BT_WOODCUTTERSHUT, TRUE);
        if (count <= 0) {
            count = 1;
        } else {
            if (count >= this->aics[aicIndex].maxWoodcutters)
                return FALSE;
            if (count >= AWCL_MANY_HUTS && DAT_AIVState.mapExtraInfo.totalWoodAvailable <= AWCL_MANY_HUTS_WOOD_AT_MOST)
                return FALSE;
            if (count >= AWCL_SOME_HUTS && DAT_AIVState.mapExtraInfo.totalWoodAvailable <= AWCL_SOME_HUTS_WOOD_AT_MOST)
                return FALSE;
        }
        return DAT_GameState.playerDataArray[playerID].currentPopulation / count
            >= this->aics[aicIndex].populationPerWoodcutter;
    }
}
}
