#include "../Entities.func.hpp"

#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x00401EA0
    void Entities::UpdateDustCloudEntity()
    {
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].unitID != 2) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength
                = DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated * 15 / 400 + 16;
            if (DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated < 400) {
                if (DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated < 8) {
                    DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
                        = DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2RelatedOffset
                        - DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated + 7;
                    return;
                }
                DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
                    = DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated * 15 / 400
                    + DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2RelatedOffset;
                return;
            }
        } else {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength
                = DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated * 7 / 200 + 24;
            if (DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated >= 200) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState
                    = OpenSHC::Map::Entities::Enums::ELS_REMOVE;
                return;
            }
            if (DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated < 12) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
                    = DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2RelatedOffset
                    - DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated / 4 + 15;
                DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength
                    = 31 - DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated / 4;
                return;
            }
            int frame = DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated * 16 / 200;
            if (frame >= 4) {
                frame = 4;
            }
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
                = DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2RelatedOffset + 11 + frame;
            return;
        }
        DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState = OpenSHC::Map::Entities::Enums::ELS_REMOVE;
    }

}
}
