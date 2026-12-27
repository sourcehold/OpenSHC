#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/IO/DecoderState.func.hpp"

#include "OpenSHC/Globals/DAT_DecoderState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047E9B0
    // FUNCTION: STRONGHOLDCRUSADER 0x0047E7E0
    int GameSynchronyState::compressPacket(int size, char* src, void* dst)
    {
        return DAT_DecoderState.compressRLE(src, dst, size);
    }

}
}
