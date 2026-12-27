#include "../Entities.func.hpp"

#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00402520
    // FUNCTION: STRONGHOLDCRUSADER 0x00402580
    void Entities::UpdateSplashEntity()
    {
        short const variant = DAT_EntityState.entityArray[DAT_CurrentEntityID].shooterUnitID_OR_seagullID;
        if (variant == 0) {
            if (DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame >= 16) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState
                    = OpenSHC::Map::Entities::Enums::ELS_REMOVE;
                DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame = 15;
            }
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
                = DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame + 1;
            DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength
                = DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame * 2;
            return;
        }
        if (variant == 1) {
            if (DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame >= 8) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState
                    = OpenSHC::Map::Entities::Enums::ELS_REMOVE;
                DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame = 7;
            }
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
                = DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame + 17;
            DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength
                = DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame * 3;
        }
    }

}
}
