#include "../TextureRenderCore.func.hpp"

#include "OpenSHC/IO/LowLevelMemory.func.hpp"

#include "OpenSHC/Globals/DAT_BlendFilterArrays.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/PTR_ARRAY_00c9a490.hpp"
#include "OpenSHC/Globals/PTR_ARRAY_Unknown_UnitGMHeights.hpp"
#include "OpenSHC/Globals/TGX_RepeatRunHandlers.hpp"
#include "OpenSHC/Globals/TGX_StreamRunHandlers.hpp"

namespace OpenSHC {
namespace UI {
    namespace Drawing {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0044CE60
        // FUNCTION: STRONGHOLDCRUSADER 0x0044CC30
        void TextureRenderCore::clearRenderLookupTables()
        {
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(TGX_RepeatRunHandlers), '\0', TGX_RepeatRunHandlers);
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(TGX_StreamRunHandlers), '\0', TGX_StreamRunHandlers);
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(PTR_ARRAY_00c9a490), '\0', PTR_ARRAY_00c9a490);
            DAT_LowLevelMemory.fillMemory_ByteValue(
                sizeof(PTR_ARRAY_Unknown_UnitGMHeights), '\0', PTR_ARRAY_Unknown_UnitGMHeights);
            DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(DAT_BlendFilterArrays), '\0', &DAT_BlendFilterArrays);
        }

    }
}
}
