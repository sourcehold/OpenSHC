#include "../AICState.func.hpp"

#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"

#include "OpenSHC/Globals/DAT_AIVState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004ECE20
    // FUNCTION: STRONGHOLDCRUSADER 0x004ECA90
    BOOLEnum AICState::shouldNotBuildKillingPits(int playerID, Map::MappersEnum commandBuildingType)
    {
        if (commandBuildingType == Map::M_MAPPER_KILLING_PIT) {
            return DAT_AIVState.mapExtraInfo.playerTotalKillingPits[playerID] >= AKLP_MAX_KILLING_PITS;
        }
        return FALSE;
    }
}
}
