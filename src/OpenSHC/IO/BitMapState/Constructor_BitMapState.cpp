#include "../BitMapState.func.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADER 0x0046C580
    BitMapState::BitMapState()
    {
        this->address = 0;
        this->surface = 0;
        this->mbr_0x18 = 0;
    }

    // The original folds this empty body with every other empty function into Global::DoNothing (0x00469F10).
    // FUNCTION: STRONGHOLDCRUSADER 0x00469F10 FOLDED
    BitMapState::~BitMapState() {}

}
}
