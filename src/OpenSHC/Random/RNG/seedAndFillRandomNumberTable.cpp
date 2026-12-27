#include "../RNG.func.hpp"

#include "OpenSHC/OS.func.hpp"

namespace OpenSHC {
namespace Random {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046A980
    // FUNCTION: STRONGHOLDCRUSADER 0x0046a760
    void RNG::seedAndFillRandomNumberTable()
    {
        OS::_srand(this->seed);
        this->index2 = 0;
        this->index1 = 0;
        for (int i = 0; i < 20000; i++) {
            this->randomNumbers[i] = OpenSHC::OS::_rand();
        }

        this->currentNumber2 = this->randomNumbers[this->index2];
        this->index2 += 1;

        this->currentNumber1 = this->randomNumbers[this->index1];
        this->index1 += 1;
    }

}
}
