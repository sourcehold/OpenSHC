#include "../LowLevelMemory.func.hpp"

namespace OpenSHC {
namespace IO {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0046B070
#ifdef UNICODE
    // FUNCTION: STRONGHOLDCRUSADER_JAPANESE 0x0046B310
    // FUNCTION: STRONGHOLDCRUSADER_CHINESE 0x0046B310
    void LowLevelMemory::copyStringUntilFirstDot(TCHAR* source, TCHAR* destination)
    {
        int length = 0;
        for (; source[length] != L'\0' && source[length] != L'.'; ++length) {
            destination[length] = source[length];
        }
        destination[length] = L'\0';
    }
#else
    // FUNCTION: STRONGHOLDCRUSADER 0x0046AE50
    void LowLevelMemory::copyStringUntilFirstDot(char* source, char* destination)
    {
        /*
            while (*source != '.' && *source != '\0') {
                *destination = *source;
                ++destination;
                ++source;
            }
        */

        __asm
        {
            mov edi, destination
            mov esi, source
        
         loop_start:
            mov al, [esi]
            
            cmp al, '.'
            je loop_end
            cmp al, 0
            je loop_end
        
            mov [edi], al
        
            add esi, 1
            add edi, 1
        
            jmp loop_start
         loop_end:
        }
    }
#endif

}
}
