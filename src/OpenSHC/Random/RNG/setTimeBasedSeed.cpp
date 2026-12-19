#include "../RNG.func.hpp"

#include "OpenSHC/OS.func.hpp"

#include <time.h>

namespace OpenSHC {
namespace Random {

    // FUNCTION: STRONGHOLDCRUSADER 0x0046A740
    void RNG::setTimeBasedSeed() { this->seed = OpenSHC::OS::__time64((__time64_t*)0); }

}
}
