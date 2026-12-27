#include "../Entities.func.hpp"

#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00402200
    // FUNCTION: STRONGHOLDCRUSADER 0x00402260
    void Entities::UpdateExplosionEntity()
    {
        short const animTick = DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame;
        if (animTick < 20) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength = 20 - animTick;
        } else if (animTick < 40) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength = 0;
        } else if (animTick < 72) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength = animTick - 40;
        } else {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength = 31;
        }
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength > 31) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength = 31;
        }
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength < 0) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength = 0;
        }
        int const nextFrame = DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame + 1;
        if (nextFrame > 71) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState = OpenSHC::Map::Entities::Enums::ELS_REMOVE;
        } else {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2 = nextFrame;
        }
        DAT_EntityState.entityArray[DAT_CurrentEntityID].imageID
            = DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2 + 80;
        DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength
            = -1 - DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength;
    }

}
}
