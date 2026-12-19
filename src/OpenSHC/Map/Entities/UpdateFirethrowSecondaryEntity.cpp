#include "../Entities.func.hpp"

#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x00401D20
    void Entities::UpdateFirethrowSecondaryEntity()
    {
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated
            >= DAT_EntityState.entityArray[DAT_CurrentEntityID].unkThree_1) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState = OpenSHC::Map::Entities::Enums::ELS_REMOVE;
        } else {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
                = DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2RelatedOffset
                + DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated;
        }
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].gmLookupValue == 1) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength = 16;
        }
    }

}
}
