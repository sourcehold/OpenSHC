#include "../Credits.func.hpp"

#include "OpenSHC/UI/Enums/CreditsElementType.hpp"
#include "OpenSHC/UI/Enums/CreditsFadeMode.hpp"

#include "OpenSHC/Globals/DAT_ARRAY_00ec0348.hpp"

namespace OpenSHC {
namespace UI {

    // FUNCTION: STRONGHOLDCRUSADER 0x004DAE90
    void Credits::InsertElementIntoArrayAt_ec0348_2(int elementType, int xSpace, int field20Unk, int field28Unk, int x,
        int y, int fadeMode, int width, int field24Unk)
    {
        if (elementType != Enums::CET_TEXT) {
            return;
        }
        int freeIndex = -1;
        for (int i = 0; i < countof(DAT_ARRAY_00ec0348::instance); i++) {
            if (DAT_ARRAY_00ec0348::instance[i].type == Enums::CET_NONE) {
                freeIndex = i;
                break;
            }
        }
        if (freeIndex == -1) {
            return;
        }
        DAT_ARRAY_00ec0348::instance[freeIndex].xSpace = xSpace;
        DAT_ARRAY_00ec0348::instance[freeIndex].blendStrength = 0.0f;
        DAT_ARRAY_00ec0348::instance[freeIndex].field_0x20 = field20Unk;
        DAT_ARRAY_00ec0348::instance[freeIndex].x = x;
        DAT_ARRAY_00ec0348::instance[freeIndex].y = y;
        DAT_ARRAY_00ec0348::instance[freeIndex].width = width;
        DAT_ARRAY_00ec0348::instance[freeIndex].field_0x24 = field24Unk;
        DAT_ARRAY_00ec0348::instance[freeIndex].type = elementType;
        DAT_ARRAY_00ec0348::instance[freeIndex].fadeMode = fadeMode;
        DAT_ARRAY_00ec0348::instance[freeIndex].field_0x28 = field28Unk;
        DAT_ARRAY_00ec0348::instance[freeIndex].field_0x1c = 7;
        if (fadeMode == Enums::CFM_FADE_IN) {
            DAT_ARRAY_00ec0348::instance[freeIndex].blendStrength = 31.0f;
        } else if (fadeMode == Enums::CFM_FADE_OUT) {
            DAT_ARRAY_00ec0348::instance[freeIndex].blendStrength = 1.0f;
        }
    }

} // namespace UI
} // namespace OpenSHC
