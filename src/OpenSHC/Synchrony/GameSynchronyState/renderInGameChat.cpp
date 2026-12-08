#include "../GameSynchronyState.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Rendering/PencilRenderCore.func.hpp"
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

    // FUNCTION: STRONGHOLDCRUSADER 0x0047F860
    void GameSynchronyState::renderInGameChat(int xPos, int yPos, int unused)
    {
        // The last four messages, newest at the bottom, each shown for ten seconds.
        this->chatMessageRenderIndex = this->DAT_ChatMessageArrayIndex;
        int const x = xPos;
        for (int message = 4; message != 0; --message) {
            // xPos is the text cursor of one line and is put back at the start of every line. That keeps the saved x in
            // a stack slot of its own, as in the original; a cursor local that is set from x where it is first used
            // reads the parameter instead (83.7%).
            xPos = x;
            if (this->DAT_ChatEventArray[this->chatMessageRenderIndex].flag == 1) {
                // read through a reference: the original loads the index again after the flag test
                int const& renderIndex = this->chatMessageRenderIndex;
                int const index = renderIndex;
                if ((int)(timeGetTime() - this->DAT_ChatEventArray[index].time) > 10000) {
                    this->DAT_ChatEventArray[index].flag = 0;
                } else {
                    int const sender = this->DAT_ChatEventArray[index].subjectPlayer;
                    int const lordID = DAT_GameState::instance.playerDataArray[sender].lordID;
                    int width = MACRO_CALL_MEMBER(Text::TextManager_Func::computeTextWidth, DAT_TextManagerObject::ptr)(
                                    this->DAT_ChatMessageSubjectPlayerNameArray[index], 19)
                        + 6;
                    width += MACRO_CALL_MEMBER(Text::TextManager_Func::computeTextWidth, DAT_TextManagerObject::ptr)(
                                 this->DAT_ChatMessageArray[this->chatMessageRenderIndex], 19)
                        + 6;
                    if (this->DAT_ChatEventArray[this->chatMessageRenderIndex].objectPlayer != 0) {
                        width
                            += MACRO_CALL_MEMBER(Text::TextManager_Func::computeTextWidth, DAT_TextManagerObject::ptr)(
                                   this->DAT_ChatMessageObjectPlayerNameArray[this->chatMessageRenderIndex], 19)
                            + 6;
                    }
                    // A sender whose lord is dead gets "(deceased)" after the name.
                    if ((lordID == 0
                            || DAT_UnitsState::instance.units[lordID].uid
                                != DAT_GameState::instance.playerDataArray[sender].lordUID
                            || DAT_UnitsState::instance.units[lordID].logicalState != Map::Units::ULS_NORMAL)
                        && (int)(DAT_GameCore::instance.mapTimeInTicks - DAT_GameCore::instance.section1127) > 200) {
                        width
                            += MACRO_CALL_MEMBER(Text::TextManager_Func::computeTextWidth, DAT_TextManagerObject::ptr)(
                                   MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                       DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 44),
                                   19)
                            + 6;
                    }
                    DAT_PencilRenderCore::instance.surfaceTarget = Rendering::Enums::RT_MAP_GAME;
                    MACRO_CALL_MEMBER(UI::Rendering::PencilRenderCore_Func::drawBlendedBlackBox,
                        DAT_PencilRenderCore::ptr)(x - 5, yPos - 4, width + x, yPos + 9, 16);
                    DAT_PencilRenderCore::instance.surfaceTarget = Rendering::Enums::RT_SCREEN_MENU;
                    MACRO_CALL_MEMBER(Text::TextManager_Func::renderInGameTextWithShadow, DAT_TextManagerObject::ptr)(
                        this->DAT_ChatMessageSubjectPlayerNameArray[this->chatMessageRenderIndex], xPos, yPos,
                        Text::TTA_LEFT,
                        DAT_RenderingDefinedData::instance
                            .ColorArray[DAT_BlendingDefinedData::instance.PlayerSlotUnitColor
                                    [this->DAT_ChatEventArray[this->chatMessageRenderIndex].subjectPlayer]],
                        0, 19, FALSE, 0);
                    if ((lordID == 0
                            || DAT_UnitsState::instance.units[lordID].uid
                                != DAT_GameState::instance.playerDataArray[sender].lordUID
                            || DAT_UnitsState::instance.units[lordID].logicalState != Map::Units::ULS_NORMAL)
                        && (int)(DAT_GameCore::instance.mapTimeInTicks - DAT_GameCore::instance.section1127) > 200) {
                        xPos += 6;
                        MACRO_CALL_MEMBER(
                            Text::TextManager_Func::renderInGameTextWithShadow, DAT_TextManagerObject::ptr)(
                            MACRO_CALL_MEMBER(Text::TextManager_Func::getTextStringInGroupAtOffset,
                                DAT_TextManagerObject::ptr)(DE::SHCDE::TEXT_MULTIPLAYER_CONNECTION, 44),
                            xPos, yPos, Text::TTA_LEFT, Rendering::Colors::COL_B8EEFB, 0, 19, TRUE, 0);
                    }
                    MACRO_CALL_MEMBER(Text::TextManager_Func::renderInGameTextWithShadow, DAT_TextManagerObject::ptr)(
                        this->DAT_ChatMessageArray[this->chatMessageRenderIndex], xPos + 6, yPos, Text::TTA_LEFT,
                        Rendering::Colors::COL_B8EEFB, 0, 19, TRUE, 0);
                    int const recipient = this->DAT_ChatEventArray[this->chatMessageRenderIndex].objectPlayer;
                    if (recipient != 0) {
                        MACRO_CALL_MEMBER(
                            Text::TextManager_Func::renderInGameTextWithShadow, DAT_TextManagerObject::ptr)(
                            this->DAT_ChatMessageObjectPlayerNameArray[this->chatMessageRenderIndex], xPos + 12, yPos,
                            Text::TTA_LEFT,
                            DAT_RenderingDefinedData::instance
                                .ColorArray[DAT_BlendingDefinedData::instance.PlayerSlotUnitColor[recipient]],
                            0, 19, TRUE, 0);
                    }
                }
            }
            --this->chatMessageRenderIndex;
            if (this->chatMessageRenderIndex < 0) {
                this->chatMessageRenderIndex = 19;
            }
            yPos -= 14;
        }
    }

}
}
