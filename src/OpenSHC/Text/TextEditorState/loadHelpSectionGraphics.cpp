#include "../TextEditorState.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"

#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045D570
    // FUNCTION: STRONGHOLDCRUSADER 0x0045D370
    void TextEditorState::loadHelpSectionGraphics()
    {
        DAT_TextureRenderCoreObject.backwardsLoadedGfxIndex_0x16C850 = 99;
        DAT_TextureRenderCoreObject.loadedGfxArray[99].backwardsOffsetInBuffer = 0;
        for (int i = 0; i < this->graphicFileCount; ++i) {
            DAT_TextureRenderCoreObject.loadGfxAtBufferEnd(this->graphicFileNames[i]);
        }
    }

}
}
