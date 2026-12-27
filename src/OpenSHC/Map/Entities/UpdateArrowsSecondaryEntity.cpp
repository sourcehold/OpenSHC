#include "../Entities.func.hpp"

#include "OpenSHC/Map/Entities/Enums/EntityLogicalState.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00401D10
    // FUNCTION: STRONGHOLDCRUSADER 0x00401D70
    void Entities::UpdateArrowsSecondaryEntity()
    {
        short const animFrame = DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame;
        short const frameCount = DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrameCount;
        if (animFrame >= frameCount) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].logicalState = OpenSHC::Map::Entities::Enums::ELS_REMOVE;
            return;
        }
        DAT_EntityState.entityArray[DAT_CurrentEntityID].blendStrength = (animFrame * 32) / frameCount;
    }

}
}
