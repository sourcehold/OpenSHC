#include "../AICState.func.hpp"

#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CB860
    // FUNCTION: STRONGHOLDCRUSADER 0x004CB610
    BOOLEnum AICState::shouldWaitWithBuildingNegativeFearFactor(int playerID, Map::MappersEnum mapper)
    {
        switch (mapper) {
        case Map::M_MAPPER_GALLOWS:
        case Map::M_MAPPER_STOCKS:
        case Map::M_MAPPER_CESS_PIT1:
        case Map::M_MAPPER_CESS_PIT2:
        case Map::M_MAPPER_CESS_PIT3:
        case Map::M_MAPPER_CESS_PIT4:
        case Map::M_MAPPER_BURNING_STAKE:
        case Map::M_MAPPER_GIBBET:
        case Map::M_MAPPER_DUNGEON:
        case Map::M_MAPPER_RACK_STRETCHING:
        case Map::M_MAPPER_RACK_FLOGGING:
        case Map::M_MAPPER_CHOPPING_BLOCK:
        case Map::M_MAPPER_DUNKING_STOOL:
            if (DAT_GameState.playerDataArray[playerID].popularity < AFFB_BAD_THINGS_MIN_POPULARITY) {
                return TRUE;
            }
            DAT_GameState.playerDataArray[playerID].aivNegativeFearFactorDelay++;
            if (DAT_GameState.playerDataArray[playerID].aivNegativeFearFactorDelay < AFFB_BAD_THINGS_DELAY) {
                return TRUE;
            }
            DAT_GameState.playerDataArray[playerID].aivNegativeFearFactorDelay = 0;
            return FALSE;
        }
        return FALSE;
    }
}
}
