#include "../Entities.func.hpp"

#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADER 0x00402580
    void Entities::UpdateEntity_31()
    {
        short const variant = DAT_EntityState.entityArray[DAT_CurrentEntityID].unitID_OR_seaGullID;
        if (variant == 0) {
            if (DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated >= 16) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState
                    = OpenSHC::Map::Entities::Enums::ELS_REMOVE;
                DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated = 15;
            }
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
                = DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated + 1;
            DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength
                = DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated * 2;
            return;
        }
        if (variant == 1) {
            if (DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated >= 8) {
                DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState
                    = OpenSHC::Map::Entities::Enums::ELS_REMOVE;
                DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated = 7;
            }
            DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
                = DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated + 17;
            DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength
                = DAT_EntityState.entityArray[DAT_CurrentEntityID].unknownAnimationFrameRelated * 3;
        }
    }

}
}
