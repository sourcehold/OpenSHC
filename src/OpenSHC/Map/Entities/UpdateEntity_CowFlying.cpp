#include "../Entities.func.hpp"

#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00402120
    // FUNCTION: STRONGHOLDCRUSADER 0x00402180
    void Entities::UpdateEntity_CowFlying()
    {
        int const entityID = DAT_CurrentEntityID;
        if (DAT_EntityState.entityArray[entityID].impactCountdown_OR_burnCounter != 0) {
            if (DAT_EntityState.entityArray[entityID].animationFrame < 100) {
                DAT_EntityState.entityArray[entityID].animationFrame = 100;
            }
            if (DAT_EntityState.entityArray[entityID].animationFrame >= 120) {
                DAT_EntityState.entityArray[entityID].animationFrame = 119;
            }
            short* const counter = &DAT_EntityState.entityArray[entityID].impactCountdown_OR_burnCounter;
            (*counter)--;
            if (*counter <= 0) {
                DAT_EntityState.entityArray[entityID].logicalState = Entities::Enums::ELS_FADING_OUT;
            }
            DAT_EntityState.entityArray[entityID].graphicType2
                = (DAT_EntityState.entityArray[entityID].animationFrame - 100) / 4 + 12
                + DAT_EntityState.entityArray[entityID].graphicType2Base;
            DAT_EntityState.entityArray[entityID].imageID = 0;
        } else {
            if (DAT_EntityState.entityArray[entityID].animationFrame >= 12) {
                DAT_EntityState.entityArray[entityID].animationFrame = 0;
            }
            DAT_EntityState.entityArray[entityID].graphicType2 = DAT_EntityState.entityArray[entityID].graphicType2Base
                + DAT_EntityState.entityArray[entityID].animationFrame;
            DAT_EntityState.entityArray[entityID].imageID
                = (short)(DAT_EntityState.entityArray[entityID].graphicType2 + 17);
        }
        if (DAT_EntityState.entityArray[entityID].orientation == 76) {
            DAT_EntityState.entityArray[entityID].orientation = 60;
            DAT_EntityState.entityArray[entityID].logicalState = Entities::Enums::ELS_FADING_OUT;
        }
    }

}
}
