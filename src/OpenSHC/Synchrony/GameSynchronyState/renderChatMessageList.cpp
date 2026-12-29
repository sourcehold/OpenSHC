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

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047FD20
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
        DAT_TextureRenderCoreObject.setScreenMenuSurfaceHeightRange(yPos - 72, yPos + 18);
        DAT_TextManagerObject.lineHeightOverride = 17;
        messagesBack = 0;
        do {
            if (this->DAT_ChatEventArray[this->chatMessageRenderIndex].flag == 1) {
                int value = (DAT_ButtonBackgroundBlendStrength - 32) * 32;
                DAT_TextManagerObject.renderInGameTextWithShadow(
                    this->DAT_ChatMessageSubjectPlayerNameArray[this->chatMessageRenderIndex], xPos, yPos,
                    Text::TTA_LEFT,
                    (uint)(DAT_RenderingDefinedData.ColorTable1[DAT_BlendingDefinedData.PlayerSlotUnitColor
                            [this->DAT_ChatEventArray[this->chatMessageRenderIndex].subjectPlayer]]),
                    0, 19, FALSE, value / 32 + 32);
                TCHAR* message = this->DAT_ChatMessageArray[this->chatMessageRenderIndex];
                value = DAT_TextManagerObject.fontSizeClassArray[19].renderOrMeasureMultilineText(
                    message, 0, 0, 494 - DAT_TextManagerObject.currentXOffset, 0, 0, 1);
                if (value > 24) {
                    value = (DAT_ButtonBackgroundBlendStrength - 32) * 32;
                    yPos -= 18;
                    linesRendered++;
                    DAT_TextManagerObject.renderInGameTextWithShadow(
                        this->DAT_ChatMessageSubjectPlayerNameArray[this->chatMessageRenderIndex], xPos, yPos,
                        Text::TTA_LEFT,
                        (uint)(DAT_RenderingDefinedData.ColorTable1[DAT_BlendingDefinedData.PlayerSlotUnitColor
                                [this->DAT_ChatEventArray[this->chatMessageRenderIndex].subjectPlayer]]),
                        0, 19, FALSE, value / 32 + 32);
                }
                value = (DAT_ButtonBackgroundBlendStrength - 32) * 32;
                DAT_TextManagerObject.renderMultilineTextWithShadow(
                    this->DAT_ChatMessageArray[this->chatMessageRenderIndex],
                    DAT_TextManagerObject.currentXOffset + 6 + xPos, yPos, 494 - DAT_TextManagerObject.currentXOffset,
                    Rendering::Colors::COL_00A2FF, Rendering::Colors::COL_003E66, 19, value / 32 + 32);
            }
            this->chatMessageRenderIndex--;
            if (this->chatMessageRenderIndex < 0) {
                this->chatMessageRenderIndex = 19;
            }
            linesRendered++;
            yPos -= 17;
        } while (linesRendered < 5 && ++messagesBack < 5);
        DAT_TextManagerObject.lineHeightOverride = 0;
        DAT_TextureRenderCoreObject.setScreenMenuSurfaceHeightRangeToResolution();
    }

}
}
