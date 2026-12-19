#include "../Meta.func.hpp"

namespace OpenSHC {

// The atexit destructors of two objects of the original's statically linked C++ library: 0x0059D7D4 runs the
// destructor at 0x00467730 on the object at 0x02427504, 0x0059D7E8 the one at 0x0057EC4D on 0x02427599. Our
// executable links its own copy of that library, which builds and destroys its objects itself, and no code of ours
// touches the original's two objects, so there is nothing left to destroy.

// STUB: STRONGHOLDCRUSADER 0x0059D7D4
void Meta::Destructor_0059d7d4() {}

// STUB: STRONGHOLDCRUSADER 0x0059D7E8
void Meta::Destructor_0059d7e8() {}

}
