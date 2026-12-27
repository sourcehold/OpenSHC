#include "../RNG.func.hpp"

namespace OpenSHC {
namespace Random {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046A9F0
    // FUNCTION: STRONGHOLDCRUSADER 0x0046a7d0
    void RNG::nextRandomNumber2()
    {
        this->currentNumber2 = this->randomNumbers[this->index2];
        this->index2++;
        if (20000 <= this->index2) {
            this->index2 = 0;
        }
    }
}

}
