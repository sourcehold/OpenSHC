#include "../AICState.func.hpp"

#include "OpenSHC/Map/MappersEnum.hpp"

#include "OpenSHC/Globals/DAT_AIVState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADER 0x004ECAB0
    BOOLEnum AICState::mapperIsWoodCuttersHutWhileNoWoodAvailable(
        undefined4 playerID, Map::MappersEnum commandBuildingType)
    {
        if (commandBuildingType == Map::M_MAPPER_WOODSMAN
            && DAT_AIVState::instance.mapExtraInfo.totalWoodAvailable <= 0)
            return TRUE;
        return FALSE;
    }
}
}
