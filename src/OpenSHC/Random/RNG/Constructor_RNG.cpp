#include "../RNG.func.hpp"

namespace OpenSHC {
namespace Random {

    // FUNCTION: STRONGHOLDCRUSADER 0x00471810
    RNG::RNG()
    {
        MACRO_CALL_MEMBER(RNG_Func::setTimeBasedSeed, this)();
        MACRO_CALL_MEMBER(RNG_Func::populateRNG1040, this)();
    }

    // The original folds this empty body with every other empty function into Global::DoNothing (0x00469F10).
    // FUNCTION: STRONGHOLDCRUSADER 0x00469F10 FOLDED
    RNG::~RNG() {}

}
}
