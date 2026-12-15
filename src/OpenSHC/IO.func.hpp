/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/IO.func.hpp'
*/

#pragma once

#include "OpenSHC/IO.hpp"
#include "OpenSHC/IO/Base64State.hpp"
namespace OpenSHC {
namespace IO_Func {

    using OpenSHC::IO::Base64State;

    MACRO_FUNCTION_RESOLVER(
        void(__cdecl*)(Base64State* state), false, Address::SHC_3BB0A8C1_0x00487080, &OpenSHC::IO::Base64EncodeInit)
    Base64EncodeInit;

    MACRO_FUNCTION_RESOLVER(char(__cdecl*)(char param_1), false, Address::SHC_3BB0A8C1_0x00487090,
        &OpenSHC::IO::Base64Encode_CharacterLookup)
    Base64Encode_CharacterLookup;

    MACRO_FUNCTION_RESOLVER(int(__cdecl*)(char* input, int length, char* output, Base64State* state), false,
        Address::SHC_3BB0A8C1_0x004870B0, &OpenSHC::IO::Base64Encode)
    Base64Encode;

} // namespace IO_Func
} // namespace OpenSHC
