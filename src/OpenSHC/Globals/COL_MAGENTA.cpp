#include "OpenSHC/Globals/COL_MAGENTA.hpp"

namespace OpenSHC {

// In its own file: cmake/data-visibility.txt compiles it in one unit with the functions that must see it.
__declspec(selectany) OpenSHC::IO::Helpers::ColorUnion COL_MAGENTA;

} // namespace OpenSHC
