#include "../Entities.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentEntityID.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00402AB0
    // FUNCTION: STRONGHOLDCRUSADER 0x00402AB0
    void Entities::UpdateBrazierEntity()
    {
        DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2
            = ((byte)DAT_EntityState.entityArray[DAT_CurrentEntityID].animationFrame & 7)
            + DAT_EntityState.entityArray[DAT_CurrentEntityID].graphicType2Base;
    }

    // The update function of entity type 16, which does nothing. The linker folds it with Global::DoNothing and the
    // empty destructors: the original keeps DoNothing's copy, Crusader Extreme this one (0x00402AE0).
    void Entities::UpdateEntityType16() { }

}
}
