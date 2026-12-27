#include "../DecoderState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00473EA0
    // FUNCTION: STRONGHOLDCRUSADER 0x00473C70
    dword DecoderState::decodeData(void* source, void* destination)
    {
        void* sourcePtr = source;
        DAT_LowLevelMemory.copyData(4, sourcePtr, &this->sizeUncompressed);
        DAT_LowLevelMemory.copyData(4, (void*)((int)sourcePtr + 4), &this->sizeCompressed);
        DAT_LowLevelMemory.copyData(4, (void*)((int)sourcePtr + 8), &source);
        this->doExplode((int*)&this->crc32, (undefined*)((int)sourcePtr + 12), this->sizeCompressed,
            (undefined*)destination, this->sizeUncompressed);
        /* source became hash */
        if (source != (void*)this->crc32) {
            return 0;
        }
        return this->sizeUncompressed;
    }

}
}
