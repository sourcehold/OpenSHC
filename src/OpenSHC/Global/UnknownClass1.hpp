/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Global/UnknownClass1.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Global {

#pragma pack(push, 1)
    // SIZE: 0x00000400
    typedef struct UnknownClass1 {

        undefined1 padding_0x0[1024]; // 0x00000000 length: 1024

        // The original folds these into Init::Constructor_Empty and Global::DoNothing, so Ghidra has no
        // functions in this namespace to generate them from; see UnknownClass1/UnknownClass1.cpp.
        UnknownClass1();
        ~UnknownClass1();
    } UnknownClass1;
#pragma pack(pop)

    static_assert_cpp98_obj(sizeof(UnknownClass1) == 1024, UnknownClass1);
} // namespace Global
} // namespace OpenSHC
