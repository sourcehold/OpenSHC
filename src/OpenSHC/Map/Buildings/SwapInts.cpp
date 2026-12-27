#include "../Buildings.func.hpp"

namespace OpenSHC {
namespace Map {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0041A750
    // FUNCTION: STRONGHOLDCRUSADER 0x0041A740
    void Buildings::SwapInts(int* first, int* second)
    {
        int const temp = *first;
        *first = *second;
        *second = temp;
    }

}
}
