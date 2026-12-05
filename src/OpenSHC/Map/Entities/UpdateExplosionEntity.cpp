#include "../Entities.func.hpp"

#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x00402260
    void Entities::UpdateExplosionEntity()
    {
        short const animTick
            = DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].unknownAnimationFrameRelated;
        if (animTick < 20) {
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].blendStrength = 20 - animTick;
        } else if (animTick < 40) {
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].blendStrength = 0;
        } else if (animTick < 72) {
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].blendStrength = animTick - 40;
        } else {
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].blendStrength = 31;
        }
        if (DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].blendStrength > 31) {
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].blendStrength = 31;
        }
        if (DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].blendStrength < 0) {
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].blendStrength = 0;
        }
        int const nextFrame
            = DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].unknownAnimationFrameRelated + 1;
        if (nextFrame > 71) {
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].logicalState
                = OpenSHC::Map::Entities::Enums::ELS_REMOVE;
        } else {
            DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].graphicType2 = nextFrame;
        }
        DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].imageID
            = DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].graphicType2 + 80;
        DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].blendStrength
            = -1 - DAT_EntityState::instance.entityArray[DAT_CurrentEntityID::instance].blendStrength;
    }

}
}
