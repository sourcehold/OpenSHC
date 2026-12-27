#include "../AICState.func.hpp"

#include "OpenSHC/AI/AICStateConstants.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CB950
    // FUNCTION: STRONGHOLDCRUSADER 0x004CB700
    BOOLEnum AICState::shouldWaitWithBuildingAPositiveFearFactor(int playerID, Map::MappersEnum mapper)
    {
        switch (mapper) {
        case Map::M_MAPPER_GARDEN1:
        case Map::M_MAPPER_GARDEN2:
        case Map::M_MAPPER_GARDEN3:
        case Map::M_MAPPER_GARDEN4:
        case Map::M_MAPPER_GARDEN5:
        case Map::M_MAPPER_GARDEN6:
        case Map::M_MAPPER_GARDEN7:
        case Map::M_MAPPER_GARDEN8:
        case Map::M_MAPPER_GARDEN9:
        case Map::M_MAPPER_GARDEN10:
        case Map::M_MAPPER_GARDEN11:
        case Map::M_MAPPER_GARDEN12:
        case Map::M_MAPPER_MAYPOLE:
        case Map::M_MAPPER_STATUE1:
        case Map::M_MAPPER_STATUE2:
        case Map::M_MAPPER_STATUE3:
        case Map::M_MAPPER_STATUE4:
        case Map::M_MAPPER_STATUE5:
        case Map::M_MAPPER_SHRINE1:
        case Map::M_MAPPER_SHRINE2:
        case Map::M_MAPPER_SHRINE3:
        case Map::M_MAPPER_SHRINE4:
        case Map::M_MAPPER_SHRINE5:
        case Map::M_MAPPER_DANCING_BEAR:
        case Map::M_MAPPER_POND1:
        case Map::M_MAPPER_POND2_SMALL:
        case Map::M_MAPPER_POND3_LARGE1:
        case Map::M_MAPPER_POND4_LARGE2:
            DAT_GameState.playerDataArray[playerID].aivPositiveFearFactorDelay += 1;
            if (DAT_GameState.playerDataArray[playerID].aivPositiveFearFactorDelay < AFFB_GOOD_THINGS_DELAY) {
                return TRUE;
            }
            DAT_GameState.playerDataArray[playerID].aivPositiveFearFactorDelay = 0;
        }
        return FALSE;
    }
}
}
