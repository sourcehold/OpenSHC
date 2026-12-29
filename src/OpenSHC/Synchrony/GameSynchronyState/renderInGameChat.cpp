#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Map/Units/UnitLogicState.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/DAT_BlendingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0047FA30
    // FUNCTION: STRONGHOLDCRUSADER 0x0047F860
    void GameSynchronyState::renderInGameChat(int xPos, int yPos, int unused)
    {
        // The last four messages, newest at the bottom, each shown for ten seconds.
        this->chatMessageRenderIndex = this->DAT_ChatMessageArrayIndex;
        int const x = xPos;
        for (int message = 4; message != 0; --message) {
            // xPos is the line's text cursor, reset at every line: this keeps the saved x in its own stack slot
            xPos = x;
            if (this->DAT_ChatEventArray[this->chatMessageRenderIndex].flag == 1) {
                if ((int)(timeGetTime() - this->DAT_ChatEventArray[this->chatMessageRenderIndex].time) > 10000) {
                    this->DAT_ChatEventArray[this->chatMessageRenderIndex].flag = 0;
                } else {
                    int const sender = this->DAT_ChatEventArray[this->chatMessageRenderIndex].subjectPlayer;
                    int const lordID = DAT_GameState.playerDataArray[sender].lordID;
                    int width = DAT_TextManagerObject.computeTextWidth(
                                    this->DAT_ChatMessageSubjectPlayerNameArray[this->chatMessageRenderIndex], 19)
                        + 6;
                    width += DAT_TextManagerObject.computeTextWidth(
                                 this->DAT_ChatMessageArray[this->chatMessageRenderIndex], 19)
                        + 6;
                    if (this->DAT_ChatEventArray[this->chatMessageRenderIndex].objectPlayer != 0) {
                        width += DAT_TextManagerObject.computeTextWidth(
                                     this->DAT_ChatMessageObjectPlayerNameArray[this->chatMessageRenderIndex], 19)
                            + 6;
                    }
                    // A sender whose lord is dead gets "(deceased)" after the name.
                    if ((lordID == 0
                            || DAT_UnitsState.units[lordID].uid != DAT_GameState.playerDataArray[sender].lordUID
                            || DAT_UnitsState.units[lordID].logicalState != Map::Units::ULS_NORMAL)
                        && (int)(DAT_GameCore.mapTimeInTicks - DAT_GameCore.section1127) > 200) {
                        width += DAT_TextManagerObject.computeTextWidth(
                                     DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                         DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 44),
                                     19)
                            + 6;
                    }
                    DAT_PencilRenderCore.surfaceTarget = Rendering::Enums::RT_MAP_GAME;
                    DAT_PencilRenderCore.drawBlendedBlackBox(
                        x - 5, yPos - OPENSHC_CHAT_BOX_ABOVE, width + x, yPos + OPENSHC_CHAT_BOX_BELOW, 16);
                    DAT_PencilRenderCore.surfaceTarget = Rendering::Enums::RT_SCREEN_MENU;
                    DAT_TextManagerObject.renderInGameTextWithShadow(
                        this->DAT_ChatMessageSubjectPlayerNameArray[this->chatMessageRenderIndex], xPos, yPos,
                        Text::TTA_LEFT,
                        DAT_RenderingDefinedData.ColorArray[DAT_BlendingDefinedData.PlayerSlotUnitColor
                                [this->DAT_ChatEventArray[this->chatMessageRenderIndex].subjectPlayer]],
                        0, 19, FALSE, 0);
                    if ((lordID == 0
                            || DAT_UnitsState.units[lordID].uid != DAT_GameState.playerDataArray[sender].lordUID
                            || DAT_UnitsState.units[lordID].logicalState != Map::Units::ULS_NORMAL)
                        && (int)(DAT_GameCore.mapTimeInTicks - DAT_GameCore.section1127) > 200) {
                        xPos += 6;
                        DAT_TextManagerObject.renderInGameTextWithShadow(
                            DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 44),
                            xPos, yPos, Text::TTA_LEFT, Rendering::Colors::COL_B8EEFB, 0, 19, TRUE, 0);
                    }
                    DAT_TextManagerObject.renderInGameTextWithShadow(
                        this->DAT_ChatMessageArray[this->chatMessageRenderIndex], xPos + 6, yPos, Text::TTA_LEFT,
                        Rendering::Colors::COL_B8EEFB, 0, 19, TRUE, 0);
                    int const recipient = this->DAT_ChatEventArray[this->chatMessageRenderIndex].objectPlayer;
                    if (recipient != 0) {
                        DAT_TextManagerObject.renderInGameTextWithShadow(
                            this->DAT_ChatMessageObjectPlayerNameArray[this->chatMessageRenderIndex], xPos + 12, yPos,
                            Text::TTA_LEFT,
                            DAT_RenderingDefinedData.ColorArray[DAT_BlendingDefinedData.PlayerSlotUnitColor[recipient]],
                            0, 19, TRUE, 0);
                    }
                }
            }
            --this->chatMessageRenderIndex;
            if (this->chatMessageRenderIndex < 0) {
                this->chatMessageRenderIndex = 19;
            }
            yPos -= OPENSHC_CHAT_LINE_STEP;
        }
    }

}
}
