#include "../Global.func.hpp"

#include "OpenSHC/OS.func.hpp"

namespace OpenSHC {

// FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045D270
// FUNCTION: STRONGHOLDCRUSADER 0x0045D060
void Global::PrintToDestination(wchar_t* destination, wchar_t const* format, ...)
{
    va_list args;
    va_start(args, format);
    OpenSHC::OS::__vswprintf(destination, (wchar_t*)format, args);
}

}
