#include "../Entities.func.hpp"

#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x00401C30
    void Entities::UpdateCatapultProjectileEntity()
    {
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].someCounter_OR_hitGround != 0) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].someCounter_OR_hitGround--;
            if (DAT_EntityState.entityArray[DAT_CurrentEntityID].someCounter_OR_hitGround <= 0) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState
                    = OpenSHC::Map::Entities::Enums::ELS_FADING_OUT;
            }
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
                = DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2RelatedOffset;
        } else {
            if (DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated >= 8) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated = 0;
            }
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
                = DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2RelatedOffset
                + DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated;
        }
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].orientation == 76) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].orientation = 60;
            DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState
                = OpenSHC::Map::Entities::Enums::ELS_FADING_OUT;
        }
    }

}
}
