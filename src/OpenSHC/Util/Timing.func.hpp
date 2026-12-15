/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Util/Timing.func.hpp'
*/

#pragma once

#include "OpenSHC/Util/Timing.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
namespace OpenSHC {
namespace Util {
    namespace Timing_Func {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        MACRO_FUNCTION_RESOLVER(
            void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x0046CF10, &OpenSHC::Util::Timing::TicksStartCounter)
        TicksStartCounter;

        MACRO_FUNCTION_RESOLVER(BOOLEnum(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x0046CF90,
            &OpenSHC::Util::Timing::TicksSinceCounterStart)
        TicksSinceCounterStart;

    } // namespace Timing_Func
} // namespace Util
} // namespace OpenSHC
