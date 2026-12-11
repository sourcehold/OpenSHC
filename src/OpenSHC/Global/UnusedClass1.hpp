/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Global/UnusedClass1.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Global {

#pragma pack(push, 1)
    // SIZE: 0x00002720
    typedef struct UnusedClass1 {

        undefined1 padding_0x0[10016]; // 0x00000000 length: 10016

        // The original folds these into Init::Constructor_Empty and Global::DoNothing, so Ghidra has no
        // functions in this namespace to generate them from; see UnusedClass1/UnusedClass1.cpp.
        UnusedClass1();
        ~UnusedClass1();
    } UnusedClass1;
#pragma pack(pop)

    static_assert_cpp98_obj(sizeof(UnusedClass1) == 10016, UnusedClass1);
} // namespace Global
} // namespace OpenSHC
