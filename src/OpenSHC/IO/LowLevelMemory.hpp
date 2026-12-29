/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/IO/LowLevelMemory.hpp'
*/

#pragma once

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "crtdefs.h"

namespace OpenSHC {
namespace IO {

    using OpenSHC::WindowsHelper::Enums::BOOLEnum;

#pragma pack(push, 1)

    // SIZE: 0x00000014
    class LowLevelMemory {
    public:
        void* src; // 0x00000000 length: 4
        void* destination; // 0x00000004 length: 4
        int size; // 0x00000008 length: 4
        int value; // 0x0000000C length: 4
        int field_0x10; // 0x00000010 length: 4

    private:
        LowLevelMemory(LowLevelMemory const&);
        void operator=(LowLevelMemory const&);

    public:
        LowLevelMemory();
        ~LowLevelMemory();

        void copyThreeBytes(void* src, void* dst);

        void fillMemory_setMemoryToValue_0x001();

        void fillMemory_setMemoryToValue_0x002();

        void fillMemory_setMemoryToValue_0x004();

        void fillMemory_setMemoryToValue_0x010();

        void fillMemory_setMemoryToValue_0x100();

        void copyData_0x001();

        void copyData_0x010();

        void copyData_0x100();

        void copyStringUntilFirstDot(TCHAR* param_1, TCHAR* param_2);

        void putFileNameAndAppendFileExtension(char* sourceName, char* dest, char* extension);
#ifdef UNICODE
        // the language versions' file names are wide; the extension is not
        void putFileNameAndAppendFileExtension(WCHAR* sourceName, WCHAR* dest, char* extension);
#endif

        BOOLEnum isLordNameCallable(char* playerLordNameUnk, char* callableLordName);

        void copyData(size_t size, void* src, void* destination);

        void fillMemory_IntegerValue(size_t size, int value, void* destination);

        void fillMemory_ShortValue(size_t size, ushort shortValue, void* dst);

        void fillMemory_ByteValue(size_t size, uchar value, void* destination);
    };

    static_assert_cpp98_obj(sizeof(LowLevelMemory) == 20, LowLevelMemory);

#pragma pack(pop)

} // namespace IO
} // namespace OpenSHC
