#include "../TextEditorState.func.hpp"

#include "OpenSHC/Globals/DAT_ARRAY_00df2b78.hpp"

namespace OpenSHC {
namespace Text {

    // NOTE: Return is essentially a "union", however, it needs to be a value for the proper structure

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045D5C0
    // FUNCTION: STRONGHOLDCRUSADER 0x0045D3C0
    uint TextEditorState::getWideCharOrWideCharPointer(int* param_1)
    {
        int result = this->helpTextBuffer[*param_1];
        *param_1 += 1;

        if (result >= L' ') {
            DAT_ARRAY_00df2b78[0] = result;

            int length = 1;
#ifdef OPENSHC_CJK
            // without spaces between words: one character, with the next one if that is printable as well
            if (this->helpTextBuffer[*param_1] >= L' ') {
                DAT_ARRAY_00df2b78[1] = this->helpTextBuffer[*param_1];
                length = 2;
                *param_1 += 1;
            }
#else
            while (this->helpTextBuffer[*param_1] >= L' ') {
                DAT_ARRAY_00df2b78[length] = this->helpTextBuffer[*param_1];
                *param_1 += 1;
                ++length;
                if (this->helpTextBuffer[*param_1 - 1] == L' ') {
                    break;
                }
            }
#endif
            DAT_ARRAY_00df2b78[length] = L'\0';
            result = (int)DAT_ARRAY_00df2b78;
        }
        return (uint)result;
    }

}
}
