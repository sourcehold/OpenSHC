#include "../Entities.func.hpp"

#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004025C0
    // FUNCTION: STRONGHOLDCRUSADER 0x00402620
    void Entities::UpdateFireEmberEntity()
    {
        DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
            = (DAT_EntityState.entityArray[DAT_CurrentEntityID].rng_1 & 7)
            + DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2Base;
        DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength = 0;
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].impactCountdown_OR_burnCounter != 0) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState = OpenSHC::Map::Entities::Enums::ELS_REMOVE;
        }
    }

}
}
