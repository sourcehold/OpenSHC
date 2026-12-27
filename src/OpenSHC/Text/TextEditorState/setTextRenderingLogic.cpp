#include "../TextEditorState.func.hpp"

#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"

#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace Text {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004615E0
    // FUNCTION: STRONGHOLDCRUSADER 0x004613E0
    void TextEditorState::setTextRenderingLogic()
    {
        if (this->helpDialogVariant != 1) {
            DAT_TextureRenderCoreObject.setRenderingRect(this->dialogContentX, this->dialogContentY,
                this->dialogContentWidth + this->dialogContentX, this->dialogContentHeight + this->dialogContentY);
            DAT_TextureRenderCoreObject.setScreenMenuSurfaceHeightRange(
                this->dialogContentY, this->dialogContentHeight + this->dialogContentY);
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = Rendering::Enums::RT_SCREEN_MENU;
        } else {
            DAT_TextureRenderCoreObject.setRenderingRect(this->dialogContentX, this->dialogContentY,
                this->dialogContentWidth + this->dialogContentX, this->dialogContentHeight + this->dialogContentY);
            DAT_TextureRenderCoreObject.setMapSurfaceHeightRange(
                this->dialogContentY, this->dialogContentHeight + this->dialogContentY);
            DAT_TextManagerObject.textSurfaceTarget = Rendering::Enums::RT_MAP_GAME;
            DAT_PencilRenderCore.surfaceTarget = Rendering::Enums::RT_MAP_GAME;
            DAT_TextureRenderCoreObject.gfxRenderTarget_0x8 = Rendering::Enums::RT_MAP_GAME;
        }
        this->processHelpRichTextTokens(TRUE);
        this->renderHelpImageHotspots();
        if (this->helpDialogVariant != 1) {
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = Rendering::Enums::RT_MAP_GAME;
            DAT_TextureRenderCoreObject.setScreenMenuSurfaceHeightRangeToResolution();
            DAT_TextureRenderCoreObject.setRenderingRectToGameResolution();
        } else {
            DAT_TextureRenderCoreObject.resetMapSurfaceHeightRange();
            DAT_TextureRenderCoreObject.setRenderingRectToGameResolution();
            DAT_TextManagerObject.textSurfaceTarget = Rendering::Enums::RT_SCREEN_MENU;
            DAT_PencilRenderCore.surfaceTarget = Rendering::Enums::RT_SCREEN_MENU;
            DAT_TextureRenderCoreObject.gfxRenderTarget_0x8 = Rendering::Enums::RT_SCREEN_MENU;
        }
    }

}
}
