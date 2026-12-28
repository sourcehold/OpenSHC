#include "../Commands.func.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004823B0
    // FUNCTION: STRONGHOLDCRUSADER 0x00482280
    void Commands::_REMOVED_COMMAND1_() { DAT_GameSynchronyState.DAT_CommandSize = 0; }

}
}
