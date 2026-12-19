#include "../RNG.func.hpp"

namespace OpenSHC {
namespace Random {

    // FUNCTION: STRONGHOLDCRUSADER 0x00471810
    RNG::RNG()
    {
        this->setTimeBasedSeed();
        this->seedAndFillRandomNumberTable();
    }

    // The original folds this empty body with every other empty function into Global::DoNothing (0x00469F10).
    // FUNCTION: STRONGHOLDCRUSADER 0x00469F10 FOLDED
    RNG::~RNG() {}

}
}
