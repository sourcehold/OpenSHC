#include "../Entities.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x00402AB0
    void Entities::UpdateBrazierEntity()
    {
        DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
            = ((byte)DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated & 7)
            + DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2RelatedOffset;
    }

}
}
