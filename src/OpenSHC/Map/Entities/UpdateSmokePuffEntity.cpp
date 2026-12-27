#include "../Entities.func.hpp"

#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00402490
    // FUNCTION: STRONGHOLDCRUSADER 0x004024F0
    void Entities::UpdateSmokePuffEntity()
    {
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].unitID != 0) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2 = 0;
            DAT_EntityState.entityArray[DAT_CurrentEntityID].unitID++;
            DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame = 0;
            DAT_EntityState.entityArray[DAT_CurrentEntityID].impactCountdown_OR_burnCounter = 1;
            return;
        }
        DAT_EntityState.entityArray[DAT_CurrentEntityID].impactCountdown_OR_burnCounter = 0;
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame >= 8) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState = OpenSHC::Map::Entities::Enums::ELS_REMOVE;
            DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame = 7;
        }
        DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
            = DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame + 1;
        DAT_EntityState.entityArray[DAT_CurrentEntityID].imageID
            = DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame + 9;
        DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength = -1;
    }

}
}
