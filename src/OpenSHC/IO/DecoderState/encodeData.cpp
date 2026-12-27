#include "../DecoderState.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00473E40
    // FUNCTION: STRONGHOLDCRUSADER 0x00473C10
    int DecoderState::encodeData(int sizeUncompressed, undefined* src, undefined* dst)
    {
        this->sizeUncompressed = sizeUncompressed;
        this->doImplode((int*)&this->crc32, &this->sizeCompressed, src, dst + 0xc, sizeUncompressed);
        DAT_LowLevelMemory.copyData(4, &this->sizeUncompressed, dst);
        DAT_LowLevelMemory.copyData(4, &this->sizeCompressed, dst + 4);
        DAT_LowLevelMemory.copyData(4, &this->crc32, dst + 8);
        return this->sizeCompressed + 12;
    }

}
}
