#include "../Init.func.hpp"

#include "OpenSHC/Meta.func.hpp"
#include "OpenSHC/OS.func.hpp"

namespace OpenSHC {
namespace Global {

    // FUNCTION: STRONGHOLDCRUSADER 0x0059CCFC
    void Init::Constructor_CreateLocaleMemoryRelated() { OS::_atexit(&Meta::Destructor_0059d7d4); }

}
}
