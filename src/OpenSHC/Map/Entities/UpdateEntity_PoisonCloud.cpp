#include "../Entities.func.hpp"

#include "OpenSHC/Map/Navigation/DirectionAlgorithmState.func.hpp"
#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_DirectionAlgorithmState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x00401FF0
    void Entities::UpdateEntity_PoisonCloud()
    {
        DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength = -1;
        DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_2++;
        short const animFrame = DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated;
        if (animFrame < 8) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
                = DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2RelatedOffset - animFrame + 15;
        } else if (animFrame > 1016) {
            if (animFrame == 1024) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState
                    = OpenSHC::Map::Entities::Enums::ELS_REMOVE;
            } else {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
                    = DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2RelatedOffset + animFrame - 1008;
                DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength
                    = (DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated - 1016) * 4;
                if (DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength > 31) {
                    DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength = 31;
                }
                DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength
                    = -1 - DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength;
            }
        } else {
            if (animFrame >= 16) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated = 8;
            }
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
                = (DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_1
                      + DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated - 8)
                    % 8
                + DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2RelatedOffset;
            if (DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_2 >= 800) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated = 1016;
            }
        }
        DAT_EntityState.entityArray[DAT_CurrentEntityID].imageID
            = DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2 + 16;
        short const linkedID = DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownDistanceRelatedValue;
        if (linkedID != 0) {
            if (DAT_EntityState.entityArray[DAT_CurrentEntityID].uidRef == DAT_EntityState.entityArray[linkedID].uid) {
                DAT_DirectionAlgorithmState.setAxisBasedDistanceResult(DAT_EntityState.entityArray[linkedID].xPosition,
                    DAT_EntityState.entityArray[linkedID].yPosition,
                    DAT_EntityState.entityArray[DAT_CurrentEntityID].xPosition,
                    DAT_EntityState.entityArray[DAT_CurrentEntityID].yPosition);
                if (DAT_DirectionAlgorithmState.distanceHigh >= 7) {
                    DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownDistanceRelatedValue = 0;
                }
            } else {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownDistanceRelatedValue = 0;
            }
        }
    }

}
}
