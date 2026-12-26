#include "../OS.func.hpp"

namespace OpenSHC {
namespace OS {

    // FUNCTION: STRONGHOLDCRUSADER 0x0047C5D0
    BOOLEnum isEqualGUID(GUID const* param_1, GUID const* param_2) { return !memcmp(param_1, param_2, sizeof(GUID)); }

}
}
