#pragma once

namespace OpenSHC {
namespace Global {

#pragma pack(push, 1)

    // Placeholder for the unidentified class of UNK_UnusedClass1Location. The original builds that global with an empty
    // constructor and destroys it with an empty destructor, and nothing else uses it. The size is the gap to the next
    // known global, so the real class may be smaller. SIZE: 0x00002720
    class UnusedClass1 {
    public:
        undefined1 unknown[10016]; // 0x00000000 length: 10016

    private:
        UnusedClass1(UnusedClass1 const&);
        void operator=(UnusedClass1 const&);

    public:
        UnusedClass1();
        ~UnusedClass1();
    };

#pragma pack(pop)

}
}
