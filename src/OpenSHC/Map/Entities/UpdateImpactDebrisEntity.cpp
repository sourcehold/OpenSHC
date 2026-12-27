#include "../Entities.func.hpp"

#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004022D0
    // FUNCTION: STRONGHOLDCRUSADER 0x00402330
    void Entities::UpdateImpactDebrisEntity()
    {
        DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
            = (DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_1 & 7) + 1
            + (DAT_EntityState.entityArray[DAT_CurrentEntityID].shooterUnitID_OR_seagullID % 3) * 8;
        DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_2++;
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_2 > 10) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState
                = OpenSHC::Map::Entities::Enums::ELS_FADING_OUT_UPDATING;
        }
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].impactCountdown_OR_burnCounter != 0) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState = OpenSHC::Map::Entities::Enums::ELS_REMOVE;
        }
    }

}
}
