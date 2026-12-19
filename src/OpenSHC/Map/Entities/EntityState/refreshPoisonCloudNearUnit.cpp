#include "../EntityState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADER 0x00401880
        void EntityState::refreshPoisonCloudNearUnit(int unitID)
        {
            for (int entityID = 1; entityID < this->maxEntityCount; entityID++) {
                if (this->entityArray[entityID].logicalState == OpenSHC::Map::Entities::Enums::ELS_ACTIVE
                    && this->entityArray[entityID].entityType == OpenSHC::Map::Entities::ET_COW_POISON_CLOUD
                    && this->entityArray[entityID].unknownAnimationFrameRelated <= 1000) {
                    DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(DAT_UnitsState.units[unitID].x,
                        DAT_UnitsState.units[unitID].y, this->entityArray[entityID].xPosition,
                        this->entityArray[entityID].yPosition);
                    if (DAT_DirectionAlgorithmState.distanceHigh < 7) {
                        this->entityArray[entityID].unknownAnimationFrameRelated = 1016;
                    }
                }
            }
        }

    }
}
}
