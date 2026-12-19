#include "../Init.func.hpp"

#include "OpenSHC/Meta.func.hpp"
#include "OpenSHC/OS.func.hpp"

namespace OpenSHC {
namespace Global {

    // FUNCTION: STRONGHOLDCRUSADER 0x0059CD1E
    void Init::Constructor_CRelated() { OS::_atexit(&Meta::Destructor_0059d7e8); }

}
}
