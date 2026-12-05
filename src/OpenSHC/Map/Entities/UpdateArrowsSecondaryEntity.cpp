#include "../Entities.func.hpp"

#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x00401D70
    void Entities::UpdateArrowsSecondaryEntity()
    {
        short const animFrame
            = DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].unknownAnimationFrameRelated;
        short const frameCount = DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].unkThree_1;
        if (animFrame >= frameCount) {
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].logicalState
                = OpenSHC::Map::Entities::Enums::ELS_REMOVE;
            return;
        }
        DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].blendStrength
            = (animFrame * 32) / frameCount;
    }

}
}
