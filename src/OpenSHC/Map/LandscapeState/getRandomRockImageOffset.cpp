#include "../LandscapeState.func.hpp"

#include "OpenSHC/Globals/DAT_OrganismDefinedData.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004F2DA0
    // FUNCTION: STRONGHOLDCRUSADER 0x004F2A10
    int LandscapeState::getRandomRockImageOffset(int index)
    {
        return DAT_OrganismDefinedData.RandomRockImageGMImageOffsets[index];
    }

}
}
