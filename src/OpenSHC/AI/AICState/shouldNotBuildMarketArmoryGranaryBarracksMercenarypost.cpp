#include "../AICState.func.hpp"

#include "OpenSHC/Map/MappersEnum.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace AI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004CBC40
    // FUNCTION: STRONGHOLDCRUSADER 0x004CB9F0
    BOOLEnum AICState::shouldNotBuildMarketArmoryGranaryBarracksMercenarypost(int playerID, Map::MappersEnum mapper)
    {
        if (DAT_GameState.playerDataArray[playerID].aiNervousActionsTracker > 0) {
            // nervous: reject market/mercenarypost/barracks/armory types
            if (mapper != Map::M_MAPPER_TRADEPOST && mapper != Map::M_MAPPER_BARRACKS_EURO
                && mapper != Map::M_MAPPER_BARRACKS_ARAB && mapper != Map::M_MAPPER_ARMOURY) {
                return mapper != Map::M_MAPPER_GRANARY;
            }
        } else {
            // not nervous: only reject if destroy tracker > 0 and not marketplace
            if (DAT_GameState.playerDataArray[playerID].aiBuildingDestroyChoiceTracker > 0
                && mapper != Map::M_MAPPER_TRADEPOST) {
                return mapper != Map::M_MAPPER_GRANARY;
            }
        }
        return FALSE;
    }
}
}
