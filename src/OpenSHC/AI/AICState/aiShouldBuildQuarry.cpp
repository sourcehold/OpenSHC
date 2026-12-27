#include "../AICState.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/AI/AITypeA.hpp"
#include "OpenSHC/Map/Buildings/BuildingType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CB580
    // FUNCTION: STRONGHOLDCRUSADER 0x004CB330
    BOOLEnum AICState::aiShouldBuildQuarry(int playerID)
    {
        int aiType = DAT_GameState.playerDataArray[playerID].aiType;
        if (aiType == AITA_NULL)
            return FALSE;
        int aicIndex = aiType - 1;
        if (this->aics[aicIndex].populationPerQuarry <= 0)
            return FALSE;

        int count = DAT_BuildingsState.countBuildingsForPlayer(playerID, Map::Buildings::BT_QUARRY, TRUE);
        if (count <= 0)
            count = 1;
        else if (count >= this->aics[aicIndex].maxQuarries)
            return FALSE;
        return DAT_GameState.playerDataArray[playerID].currentPopulation / count
            >= this->aics[aicIndex].populationPerQuarry;
    }
}
}
