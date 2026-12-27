#include "../UnitsState.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00537090
        // FUNCTION: STRONGHOLDCRUSADER 0x00536C70
        void UnitsState::queueEscapeCommand()
        {
            DAT_GameSynchronyState.DAT_GameCommandParam0 = 0;
            DAT_GameSynchronyState.queueCommand(OpenSHC::Synchrony::GCT_ESCAPE);
        }

    }
}
}
