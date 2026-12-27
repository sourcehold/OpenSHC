#include "../Entities.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Entities/EntityStateConstants.hpp"
#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"
#include "OpenSHC/Map/EntitiesConstants.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00401F90
    // FUNCTION: STRONGHOLDCRUSADER 0x00401FF0
    void Entities::UpdateEntity_PoisonCloud()
    {
        DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength = -1;
        DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_2++;
        short const animFrame = DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame;
        if (animFrame < 8) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
                = DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2Base - animFrame + 15;
        } else if (animFrame > 1016) {
            if (animFrame == 1024) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState
                    = OpenSHC::Map::Entities::Enums::ELS_REMOVE;
            } else {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
                    = DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2Base + animFrame - 1008;
                DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength
                    = (DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame - 1016) * 4;
                if (DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength > 31) {
                    DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength = 31;
                }
                DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength
                    = -1 - DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength;
            }
        } else {
            if (animFrame >= 16) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame = 8;
            }
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
                = (DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_1
                      + DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame - 8)
                    % 8
                + DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2Base;
            if (DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_2 >= Entities::PCL_TICKS) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame = 1016;
            }
        }
        DAT_EntityState.entityArray[DAT_CurrentEntityID].imageID
            = DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2 + 16;
        short const linkedID = DAT_EntityState.entityArray[DAT_CurrentEntityID].nearbyClaimedCloudID;
        if (linkedID != 0) {
            if (DAT_EntityState.entityArray[DAT_CurrentEntityID].uidRef == DAT_EntityState.entityArray[linkedID].uid) {
                DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(DAT_EntityState.entityArray[linkedID].xPosition,
                    DAT_EntityState.entityArray[linkedID].yPosition,
                    DAT_EntityState.entityArray[DAT_CurrentEntityID].xPosition,
                    DAT_EntityState.entityArray[DAT_CurrentEntityID].yPosition);
                if (DAT_DirectionAlgorithmState.distanceHigh >= Entities::PCCU_RADIUS) {
                    DAT_EntityState.entityArray[DAT_CurrentEntityID].nearbyClaimedCloudID = 0;
                }
            } else {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].nearbyClaimedCloudID = 0;
            }
        }
    }

}
}
