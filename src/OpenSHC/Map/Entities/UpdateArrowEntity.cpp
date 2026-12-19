#include "../Entities.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x00401BA0
    void Entities::UpdateArrowEntity()
    {
        DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
            = DAT_EntityState.entityArray[DAT_CurrentEntityID].rotationFrameIndex * 16
            + DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2RelatedOffset
            + DAT_EntityState.entityArray[DAT_CurrentEntityID].screenDirection;
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].someCounter_OR_hitGround != 0) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].someCounter_OR_hitGround -= 1;
            if (DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_2 != 0) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].someCounter_OR_hitGround = 0;
            }
            if (DAT_EntityState.entityArray[DAT_CurrentEntityID].someCounter_OR_hitGround <= 0) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState = 7;
            }
        }
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].orientation == 76) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].orientation = 60;
            DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState = 7;
        }
    }

}
}
