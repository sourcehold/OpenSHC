#include "../AICState.func.hpp"

#include "OpenSHC/Map/MappersEnum.hpp"

#include "OpenSHC/Globals/DAT_AIVState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADER 0x004ECA90
    BOOLEnum AICState::shouldNotBuildKillingPits(int playerID, Map::MappersEnum commandBuildingType)
    {
        if (commandBuildingType == Map::M_MAPPER_KILLING_PIT) {
            return DAT_AIVState::instance.mapExtraInfo.playerTotalKillingPits[playerID] >= 100;
        }
        return FALSE;
    }
}
}
