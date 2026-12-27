#include "../UnitsState.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x005374E0
        // FUNCTION: STRONGHOLDCRUSADER 0x005370C0
        void UnitsState::extendRallyPoint(int tribeID, int mouseX, int mouseY, int rallyCount)
        {
            DAT_GameSynchronyState.DAT_GameCommandParam0 = tribeID;
            DAT_GameSynchronyState.DAT_GameCommandParam1 = mouseX;
            DAT_GameSynchronyState.DAT_GameCommandParam2 = mouseY;
            DAT_GameSynchronyState.DAT_GameCommandParam3 = rallyCount;
            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_UNIT_EXTEND_RALLY_POINT);
        }

    }
}
}
