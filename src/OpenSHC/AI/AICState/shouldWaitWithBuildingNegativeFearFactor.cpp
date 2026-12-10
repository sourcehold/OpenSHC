#include "../AICState.func.hpp"

#include "OpenSHC/Map/MappersEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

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
            if (DAT_GameState::instance.playerDataArray[playerID].popularity < 5000) {
                return TRUE;
            }
            DAT_GameState::instance.playerDataArray[playerID].aivNegativeFearFactorDelay++;
            if (DAT_GameState::instance.playerDataArray[playerID].aivNegativeFearFactorDelay < 100) {
                return TRUE;
            }
            DAT_GameState::instance.playerDataArray[playerID].aivNegativeFearFactorDelay = 0;
            return FALSE;
        }
        return FALSE;
    }
}
}
