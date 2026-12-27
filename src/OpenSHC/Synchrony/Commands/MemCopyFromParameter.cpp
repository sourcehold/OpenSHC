#include "../Commands.func.hpp"

#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00488590
    // FUNCTION: STRONGHOLDCRUSADER 0x00488480
    void Commands::MemCopyFromParameter(char* dest, size_t size, undefined4 playerID)
    {
        char message[1000];
        char* const received = (char*)OpenSHC::OS::_malloc(size);
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
            received, size, Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        for (int i = 0; i < (int)size; ++i) {
            if (received[i] != dest[i]) {
                OpenSHC::OS::_sprintf(
                    message, s_ID_d_OF_d_M_d_S_d_005a72d8, playerID, i, (int)received[i], (int)dest[i]);
            }
            dest[i] = received[i];
        }
        OpenSHC::OS::_free_base(received);
    }

}
}
