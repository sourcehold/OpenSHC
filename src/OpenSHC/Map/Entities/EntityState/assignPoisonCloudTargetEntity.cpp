#include "../EntityState.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Entities/EntityStateConstants.hpp"
#include "OpenSHC/Map/Entities/EntityType.hpp"
#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Entities {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00401910
        // FUNCTION: STRONGHOLDCRUSADER 0x00401910
        void EntityState::assignPoisonCloudTargetEntity(int claimedCloudID)
        {
            for (int cloudEntityID = 1; cloudEntityID < this->maxEntityCount; cloudEntityID++) {
                if (this->entityArray[cloudEntityID].logicalState == OpenSHC::Map::Entities::Enums::ELS_ACTIVE
                    && this->entityArray[cloudEntityID].entityType == OpenSHC::Map::Entities::ET_COW_POISON_CLOUD
                    && this->entityArray[cloudEntityID].animationFrame <= 1000
                    && this->entityArray[cloudEntityID].unitID_healer == 0
                    && this->entityArray[cloudEntityID].nearbyClaimedCloudID == 0) {
                    DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(this->entityArray[cloudEntityID].xPosition,
                        this->entityArray[cloudEntityID].yPosition, this->entityArray[claimedCloudID].xPosition,
                        this->entityArray[claimedCloudID].yPosition);
                    if (DAT_DirectionAlgorithmState.distanceHigh < PCCU_RADIUS) {
                        this->entityArray[cloudEntityID].nearbyClaimedCloudID = claimedCloudID;
                        this->entityArray[cloudEntityID].uidRef = DAT_EntityState.entityArray[claimedCloudID].uid;
                    }
                }
            }
        }

    }
}
}
