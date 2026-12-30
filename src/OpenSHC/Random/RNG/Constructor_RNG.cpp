#include "../RNG.func.hpp"

namespace OpenSHC {
namespace Random {

    // FUNCTION: STRONGHOLDCRUSADER 0x00471810
    RNG::RNG()
    {
        this->setTimeBasedSeed();
        this->seedAndFillRandomNumberTable();
    }

}
}
