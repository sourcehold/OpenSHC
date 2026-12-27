#include "../AICState.func.hpp"

#include "OpenSHC/Map/MappersEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004ECDC0
    // FUNCTION: STRONGHOLDCRUSADER 0x004ECA30
    BOOLEnum AICState::shouldNotBeBuildingGranary(int playerID, Map::MappersEnum commandBuildingType)
    {
        if (commandBuildingType != Map::M_MAPPER_GRANARY) {
            return FALSE;
        }
        return !DAT_GameState.playerDataArray[playerID].granaryIsAlmostFilledUp;
    }
}
}
