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

#ifdef OPENSHC_EXTREME
    namespace Entities {
        // Crusader Extreme has an empty function here that nothing calls. It is the same code as Global::DoNothing and
        // the empty destructors, and Extreme's linker keeps this copy for all of them (0x00402AE0).
        void __cdecl UnusedEmptyFunction() { }
    }
// nothing calls it, so /OPT:REF would drop it before the linker folds the copies
#pragma comment(linker, "/INCLUDE:?UnusedEmptyFunction@Entities@Map@OpenSHC@@YAXXZ")
#endif

}
}
