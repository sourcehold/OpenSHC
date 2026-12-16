#include "../Entities.func.hpp"

#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x00401E20
    void Entities::UpdateBallistaBoltEntity()
    {
        DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
            = (DAT_EntityState.entityArray[DAT_CurrentEntityID].screenDirection + 8) % 16
            + DAT_EntityState.entityArray[DAT_CurrentEntityID].rotationFrameIndex * 16
            + DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2RelatedOffset;
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].someCounter_OR_hitGround != 0) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].someCounter_OR_hitGround--;
            if (DAT_EntityState.entityArray[DAT_CurrentEntityID].someCounter_OR_hitGround <= 0) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState
                    = OpenSHC::Map::Entities::Enums::ELS_FADING_OUT;
            }
        }
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].orientation == 76) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].orientation = 60;
            DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState
                = OpenSHC::Map::Entities::Enums::ELS_FADING_OUT;
        }
    }

}
}
