#include "../EntityState.func.hpp"

#include "OpenSHC/Map/Entities/Enums/EntityConstants.hpp"
#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_GameState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00401150
        // FUNCTION: STRONGHOLDCRUSADER 0x00401150
        BOOLEnum EntityState::playerHasEntityOfType(int playerID, EntityType entityType)
        {
            if (entityType == ET_GOLD_POPUP) {
                if (DAT_GameState.playerDataArray[playerID].goldPopupCooldown != 0) {
                    return TRUE;
                }
            } else if (entityType == ET_POPULARITY_POPUP
                && DAT_GameState.playerDataArray[playerID].popularityPopupCooldown != 0) {
                return TRUE;
            }
            for (int i = 1; i < OpenSHC::Map::Entities::Enums::EC_POPUP_RESERVED; i++) {
                if (this->entityArray[i].logicalState != OpenSHC::Map::Entities::Enums::ELS_UNUSED
                    && this->entityArray[i].entityType == entityType && this->entityArray[i].owner == playerID) {
                    return TRUE;
                }
            }
            return FALSE;
        }

    }
}
}
