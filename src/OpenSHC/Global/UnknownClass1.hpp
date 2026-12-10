#pragma once

namespace OpenSHC {
namespace Global {

#pragma pack(push, 1)

    // Placeholder for the unidentified class of UNK_UnknownClassLocation2. The original builds that global with an
    // empty constructor and destroys it with an empty destructor, and nothing else uses it. The size is the gap to the
    // next known global, so the real class may be smaller. SIZE: 0x00000400
    class UnknownClass1 {
    public:
        undefined1 unknown[1024]; // 0x00000000 length: 1024

    private:
        UnknownClass1(UnknownClass1 const&);
        void operator=(UnknownClass1 const&);

    public:
        UnknownClass1();
        ~UnknownClass1();
    };

#pragma pack(pop)

}
}
