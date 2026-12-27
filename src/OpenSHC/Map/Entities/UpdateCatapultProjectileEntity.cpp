#include "../Entities.func.hpp"

#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00401C30
    // FUNCTION: STRONGHOLDCRUSADER 0x00401C30
    void Entities::UpdateCatapultProjectileEntity()
    {
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].impactCountdown_OR_burnCounter != 0) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].impactCountdown_OR_burnCounter--;
            if (DAT_EntityState.entityArray[DAT_CurrentEntityID].impactCountdown_OR_burnCounter <= 0) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState
                    = OpenSHC::Map::Entities::Enums::ELS_FADING_OUT;
            }
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
                = DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2Base;
        } else {
            if (DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame >= 8) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame = 0;
            }
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
                = DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2Base
                + DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame;
        }
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].orientation == 76) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].orientation = 60;
            DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState
                = OpenSHC::Map::Entities::Enums::ELS_FADING_OUT;
        }
    }

}
}
