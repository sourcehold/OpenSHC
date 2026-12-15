#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/Text/FontSizeClass.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/DAT_BlendingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ButtonBackgroundBlendStrength.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADER 0x0047FB50
    void GameSynchronyState::renderChatMessageList(int xPos, int yPos, int messagesBack)
    {
        int renderIndex = this->DAT_ChatMessageArrayIndex - messagesBack;
        this->chatMessageRenderIndex = renderIndex;
        if (renderIndex < 0) {
            renderIndex += 20;
            this->chatMessageRenderIndex = renderIndex;
        }
        int linesRendered = 0;
        MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::setScreenMenuSurfaceHeightRange,
            DAT_TextureRenderCoreObject::ptr)(yPos - 72, yPos + 18);
        DAT_TextManagerObject::instance.field_0x34 = 17;
        messagesBack = 0;
        do {
            if (this->DAT_ChatEventArray[this->chatMessageRenderIndex].flag == 1) {
                int value = (DAT_ButtonBackgroundBlendStrength::instance - 32) * 32;
                MACRO_CALL_MEMBER(Text::TextManager_Func::renderInGameTextWithShadow, DAT_TextManagerObject::ptr)(
                    this->DAT_ChatMessageSubjectPlayerNameArray[this->chatMessageRenderIndex], xPos, yPos,
                    Text::TTA_LEFT,
                    (uint)(DAT_RenderingDefinedData::instance
                            .ColorTable1[DAT_BlendingDefinedData::instance.PlayerSlotUnitColor
                                    [this->DAT_ChatEventArray[this->chatMessageRenderIndex].subjectPlayer]]),
                    0, 19, FALSE, value / 32 + 32);
                char* message = this->DAT_ChatMessageArray[this->chatMessageRenderIndex];
                value = MACRO_CALL_MEMBER(Text::FontSizeClass_Func::renderMultilineTextUnk,
                    &DAT_TextManagerObject::instance.fontSizeClassArray[19])(
                    message, 0, 0, 494 - DAT_TextManagerObject::instance.currentXOffset_0x0, 0, 0, 1);
                if (value > 24) {
                    value = (DAT_ButtonBackgroundBlendStrength::instance - 32) * 32;
                    yPos -= 18;
                    linesRendered++;
                    MACRO_CALL_MEMBER(Text::TextManager_Func::renderInGameTextWithShadow, DAT_TextManagerObject::ptr)(
                        this->DAT_ChatMessageSubjectPlayerNameArray[this->chatMessageRenderIndex], xPos, yPos,
                        Text::TTA_LEFT,
                        (uint)(DAT_RenderingDefinedData::instance
                                .ColorTable1[DAT_BlendingDefinedData::instance.PlayerSlotUnitColor
                                        [this->DAT_ChatEventArray[this->chatMessageRenderIndex].subjectPlayer]]),
                        0, 19, FALSE, value / 32 + 32);
                }
                value = (DAT_ButtonBackgroundBlendStrength::instance - 32) * 32;
                MACRO_CALL_MEMBER(Text::TextManager_Func::renderMultilineText6Unk, DAT_TextManagerObject::ptr)(
                    this->DAT_ChatMessageArray[this->chatMessageRenderIndex],
                    DAT_TextManagerObject::instance.currentXOffset_0x0 + 6 + xPos, yPos,
                    494 - DAT_TextManagerObject::instance.currentXOffset_0x0, Rendering::Colors::COL_00A2FF,
                    Rendering::Colors::COL_003E66, 19, value / 32 + 32);
            }
            this->chatMessageRenderIndex--;
            if (this->chatMessageRenderIndex < 0) {
                this->chatMessageRenderIndex = 19;
            }
            linesRendered++;
            yPos -= 17;
        } while (linesRendered < 5 && ++messagesBack < 5);
        DAT_TextManagerObject::instance.field_0x34 = 0;
        MACRO_CALL_MEMBER(UI::Drawing::TextureRenderCore_Func::setScreenMenuSurfaceHeightRangeToResolution,
            DAT_TextureRenderCoreObject::ptr)();
    }

}
}
