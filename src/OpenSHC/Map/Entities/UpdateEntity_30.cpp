#include "../Entities.func.hpp"

#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x004024F0
    void Entities::UpdateEntity_30()
    {
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].unitID != 0) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2 = 0;
            DAT_EntityState.entityArray[DAT_CurrentEntityID].unitID++;
            DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated = 0;
            DAT_EntityState.entityArray[DAT_CurrentEntityID].someCounter_OR_hitGround = 1;
            return;
        }
        DAT_EntityState.entityArray[DAT_CurrentEntityID].someCounter_OR_hitGround = 0;
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated >= 8) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState = OpenSHC::Map::Entities::Enums::ELS_REMOVE;
            DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated = 7;
        }
        DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
            = DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated + 1;
        DAT_EntityState.entityArray[DAT_CurrentEntityID].imageID
            = DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated + 9;
        DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength = -1;
    }

}
}
