#include "../EntityState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Entities/EntityStateConstants.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00401A50
        // FUNCTION: STRONGHOLDCRUSADER 0x00401A50
        BOOLEnum EntityState::isBrazierNearby(int unitX, int unitY, int unitZ)
        {
            for (int entityID = 1; entityID < this->maxEntityCount; entityID++) {
                if (this->entityArray[entityID].logicalState == OpenSHC::Map::Entities::Enums::ELS_ACTIVE
                    && this->entityArray[entityID].entityType == OpenSHC::Map::Entities::ET_BRAZIER) {
                    DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(
                        unitX, unitY, this->entityArray[entityID].xPosition, this->entityArray[entityID].yPosition);
                    if (DAT_DirectionAlgorithmState.distanceHigh <= BRR_TILES
                        && abs(unitZ - this->entityArray[entityID].height) < BRR_MAX_HEIGHT_DIFFERENCE) {
                        return TRUE;
                    }
                }
            }
            return FALSE;
        }

    }
}
}
