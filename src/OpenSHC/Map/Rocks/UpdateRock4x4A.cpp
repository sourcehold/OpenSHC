#include "../Rocks.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentRockID.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F2F30
    // FUNCTION: STRONGHOLDCRUSADER 0x004F2BA0
    void Rocks::UpdateRock4x4A() { DAT_LandscapeState.rocks[DAT_CurrentRockID].gfx = 65; }

}
}
