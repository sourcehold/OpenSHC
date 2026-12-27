#include "../Credits.func.hpp"

#include "OpenSHC/UI/Enums/CreditsElementType.hpp"
#include "OpenSHC/UI/Enums/CreditsFadeMode.hpp"

#include "OpenSHC/Globals/DAT_ARRAY_00ec0348.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DB220
    // FUNCTION: STRONGHOLDCRUSADER 0x004DAE90
    void Credits::AddCreditsTextElement(int elementType, int xSpace, int field20Unk, int field28Unk, int x, int y,
        int fadeMode, int width, int field24Unk)
    {
        if (elementType != Enums::CET_TEXT) {
            return;
        }
        int freeIndex = -1;
        for (int i = 0; i < countof(DAT_ARRAY_00ec0348); i++) {
            if (DAT_ARRAY_00ec0348[i].type == Enums::CET_NONE) {
                freeIndex = i;
                break;
            }
        }
        if (freeIndex == -1) {
            return;
        }
        DAT_ARRAY_00ec0348[freeIndex].xSpace = xSpace;
        DAT_ARRAY_00ec0348[freeIndex].blendStrength = 0.0f;
        DAT_ARRAY_00ec0348[freeIndex].fontSize = field20Unk;
        DAT_ARRAY_00ec0348[freeIndex].x = x;
        DAT_ARRAY_00ec0348[freeIndex].y = y;
        DAT_ARRAY_00ec0348[freeIndex].width = width;
        DAT_ARRAY_00ec0348[freeIndex].isSingleLine = field24Unk;
        DAT_ARRAY_00ec0348[freeIndex].type = elementType;
        DAT_ARRAY_00ec0348[freeIndex].fadeMode = fadeMode;
        DAT_ARRAY_00ec0348[freeIndex].textColorType = field28Unk;
        DAT_ARRAY_00ec0348[freeIndex].layer = 7;
        if (fadeMode == Enums::CFM_FADE_IN) {
            DAT_ARRAY_00ec0348[freeIndex].blendStrength = 31.0f;
        } else if (fadeMode == Enums::CFM_FADE_OUT) {
            DAT_ARRAY_00ec0348[freeIndex].blendStrength = 1.0f;
        }
    }

} // namespace UI
} // namespace OpenSHC
