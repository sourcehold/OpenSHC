#include "../TribesState.func.hpp"

#include "OpenSHC/OS.func.hpp"

namespace OpenSHC {
namespace Map {
    namespace Units {

        // Old record layout: 0x26C bytes per tribe (100-word member bitmask), tail of 0x16C bytes at old offset 0x100.
        // The original calls the CRT memmove at 0x583760 twice (the first one guarded by dst != src, 0x523F16),
        // through the OS_Func::_memmove resolver. The new second half of the
        // bitmask is zeroed with rep stosd (0x32 dwords, 0x523F62): MSVC 2005 emits that for this loop but a call for
        // memset(p, 0, 200) (tested). receivedMapVersion is compared signed (jge at 0x523EFF). Tribes 0x4E1 down to 0.
        // FUNCTION: STRONGHOLDCRUSADER 0x00523EF0
        void TribesState::upgradeTribeArrayLayoutForMapVersion(
            PackagedFileMagicNum receivedMapVersion, PackagedFileMagicNum packagerMapVersion)
        {
            if (receivedMapVersion != packagerMapVersion && (int)receivedMapVersion < 0xa9) {
                for (int tribeIndex = countof(this->tribes) - 1; tribeIndex >= 0; --tribeIndex) {
                    char* const oldRecord = (char*)this->tribes + tribeIndex * 0x26c;
                    Tribe* const tribe = &this->tribes[tribeIndex];
                    if ((void*)tribe != (void*)oldRecord) {
                        MACRO_CALL(OpenSHC::OS_Func::_memmove)(tribe, oldRecord, 0x26c);
                    }
                    MACRO_CALL(OpenSHC::OS_Func::_memmove)(&tribe->field_0x1c8, oldRecord + 0x100, 0x16c);
                    for (int wordIndex = 100; wordIndex < countof(tribe->unitSelectionBitMasked); ++wordIndex) {
                        tribe->unitSelectionBitMasked[wordIndex] = 0;
                    }
                }
            }
        }

    }
}
}
