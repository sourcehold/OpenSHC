#include "../Entities.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00402340
    // FUNCTION: STRONGHOLDCRUSADER 0x004023A0
    void Entities::UpdateCrowEntity()
    {
        if (DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame >= 12) {
            DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame = 0;
        }
        DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
            = DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame + 1
            + DAT_EntityState.entityArray[DAT_CurrentEntityID].screenDirection * 12;
        DAT_EntityState.entityArray[DAT_CurrentEntityID].imageID
            = DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2;
    }

}
}
