#include "../AICState.func.hpp"

#include "OpenSHC/Map/MappersEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004ECDF0
    // FUNCTION: STRONGHOLDCRUSADER 0x004ECA60
    BOOLEnum AICState::shouldNotBeBuildingArmoury(int playerID, Map::MappersEnum commandBuildingType)
    {
        if (commandBuildingType != Map::M_MAPPER_ARMOURY) {
            return FALSE;
        }
        return DAT_GameState.playerDataArray[playerID].isArmouryAlmostFilledUp == 0;
    }
}
}
