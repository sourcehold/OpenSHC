#include "../Entities.func.hpp"

#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x00401D20
    void Entities::UpdateFirethrowSecondaryEntity()
    {
        if (DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].unknownAnimationFrameRelated
            >= DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].unkThree_1) {
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].logicalState
                = OpenSHC::Map::Entities::Enums::ELS_REMOVE;
        } else {
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].graphicType2
                = DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].graphicType2RelatedOffset
                + DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].unknownAnimationFrameRelated;
        }
        if (DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].gmLookupValue == 1) {
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].blendStrength = 16;
        }
    }

}
}
