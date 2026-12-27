#include "../Rocks.func.hpp"

#include "OpenSHC/Globals/DAT_CurrentRockID.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F2EB0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F2B20
    void Rocks::UpdateRock3x3A() { DAT_LandscapeState.rocks[DAT_CurrentRockID].gfx = 321; }

}
}
