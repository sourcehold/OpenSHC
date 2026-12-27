#include "../LowLevelMemory.func.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00471A80
    // FUNCTION: STRONGHOLDCRUSADER 0x00471860
    void LowLevelMemory::fillMemory_IntegerValue(size_t size, int value, void* destination)
    {
        this->size = size;
        this->value = value;
        this->destination = destination;
        this->fillMemory_setMemoryToValue_0x100();
        this->fillMemory_setMemoryToValue_0x010();
        this->fillMemory_setMemoryToValue_0x004();
    }

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00471AB0
    // FUNCTION: STRONGHOLDCRUSADER 0x00471890
    void LowLevelMemory::fillMemory_ShortValue(size_t size, unsigned short value, void* destination)
    {
        this->size = size;
        this->value = value * 0x00010001;
        this->destination = destination;
        this->fillMemory_setMemoryToValue_0x100();
        this->fillMemory_setMemoryToValue_0x010();
        this->fillMemory_setMemoryToValue_0x002();
    }

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00471AE0
    // FUNCTION: STRONGHOLDCRUSADER 0x004718c0
    void LowLevelMemory::fillMemory_ByteValue(size_t size, unsigned char value, void* destination)
    {
        this->size = size;
        this->value = value * 0x01010101;
        this->destination = destination;
        this->fillMemory_setMemoryToValue_0x100();
        this->fillMemory_setMemoryToValue_0x010();
        this->fillMemory_setMemoryToValue_0x001();
    }

}
}
