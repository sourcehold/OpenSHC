#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/IO/DecoderState.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_DecoderState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047E9D0
    // FUNCTION: STRONGHOLDCRUSADER 0x0047E800
    void GameSynchronyState::decompressTooLongPacketData(byte* source, byte* destination)
    {
        size_t const size = DAT_DecoderState.decompressRLE((char*)source, (char*)this->DAT_PacketDecodingDestination);
        DAT_LowLevelMemory.copyData(size, this->DAT_PacketDecodingDestination, destination);
    }

}
}
