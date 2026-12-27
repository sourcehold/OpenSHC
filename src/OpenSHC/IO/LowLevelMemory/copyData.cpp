#include "../LowLevelMemory.func.hpp"

namespace OpenSHC {
namespace IO {

    // NOTE: The calls to the copyData... functions are optimized in "copyData", which means the compiler knew the
    //   content of these functions. The most likely thing is that these functions shared a file. It does therefore only
    //   work if the resolvers are active.

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00471A50
    // FUNCTION: STRONGHOLDCRUSADER 0x00471830
    void LowLevelMemory::copyData(size_t size, void* src, void* destination)
    {
        this->size = size;
        this->src = src;
        this->destination = destination;
        this->copyData_0x100();
        this->copyData_0x010();
        this->copyData_0x001();
    }

}
}
