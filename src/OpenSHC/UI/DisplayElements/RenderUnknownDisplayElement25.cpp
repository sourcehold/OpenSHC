#include "../DisplayElements.func.hpp"

#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Rendering/PencilRenderCore.func.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"

#include "OpenSHC/Globals/DAT_BlendingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"

#include <string.h>

namespace OpenSHC {
namespace UI {
    namespace DisplayElements {

        // FUNCTION: STRONGHOLDCRUSADER 0x004B0820
        void RenderUnknownDisplayElement25(int posX, int posY, DWORD elementState)
        {
            int column = 0;
            for (int player = 1; player < 9; ++player) {
                if (DAT_GameSynchronyState::instance.currentPlayerFullIDArray[player] == -1) {
                    continue;
                }
                char name[100];
                strncpy(name, DAT_GameSynchronyState::instance.DAT_PlayerNames[player], 99);
                name[99] = '\0';
                int const nameLength = strlen(name);
                int nameWidth = 0;
                for (int i = 0; i < nameLength; ++i) {
                    if (name[i] == '\n') {
                        name[i] = ' ';
                    }
                    nameWidth += MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextManager_Func::getCharWidth, DAT_TextManagerObject::ptr)(name[i], 18);
                    if (nameWidth > 170) {
                        name[i] = '\0';
                        break;
                    }
                }
                DAT_PencilRenderCore::instance.surfaceTarget = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                MACRO_CALL_MEMBER(
                    OpenSHC::UI::Rendering::PencilRenderCore_Func::drawBlendedBlackBox, DAT_PencilRenderCore::ptr)(
                    posX + column * 200 - 95, posY - 5, posX + column * 200 + 95, posY + 50, 16);
                DAT_PencilRenderCore::instance.surfaceTarget = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderInGameTextWithShadow,
                    DAT_TextManagerObject::ptr)(name, posX + column * 200, posY, OpenSHC::Text::TTA_CENTER,
                    DAT_RenderingDefinedData::instance
                        .ColorArray[DAT_BlendingDefinedData::instance.PlayerSlotUnitColor[player]],
                    0, 18, FALSE, 0);
                int numberWidth;
                if ((int)DAT_GameSynchronyState::instance.skirmishPoints >= 1000000) {
                    numberWidth = 77;
                } else if ((int)DAT_GameSynchronyState::instance.skirmishPoints >= 100000) {
                    numberWidth = 66;
                } else if ((int)DAT_GameSynchronyState::instance.skirmishPoints >= 10000) {
                    numberWidth = 55;
                } else if ((int)DAT_GameSynchronyState::instance.skirmishPoints >= 1000) {
                    numberWidth = 44;
                } else if ((int)DAT_GameSynchronyState::instance.skirmishPoints >= 100) {
                    numberWidth = 33;
                } else if ((int)DAT_GameSynchronyState::instance.skirmishPoints >= 10) {
                    numberWidth = 22;
                } else {
                    numberWidth = 11;
                }
                int divisor = 10000000;
                BOOL numberStarted = FALSE;
                int digit = 7;
                // the column's offset in a local of its own puts its sum in front of the loop's start value
                int const columnX = column * 200;
                for (int digitOffsetX = 77; digitOffsetX >= 0; digitOffsetX -= 11) {
                    int const digitValue
                        = (DAT_GameState::instance.playerDataArray[player].field_0x229c / divisor) % 10;
                    if (digitValue != 0 || numberStarted || digit == 0) {
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumber2, DAT_TextManagerObject::ptr)(
                            digitValue, posX + columnX + numberWidth / 2 - digitOffsetX, posY + 25,
                            OpenSHC::Text::TTA_RIGHT,
                            DAT_RenderingDefinedData::instance
                                .ColorArray[DAT_BlendingDefinedData::instance.PlayerSlotUnitColor[player]],
                            0, 17, FALSE, 0);
                        numberStarted = TRUE;
                    }
                    divisor /= 10;
                    if (divisor < 1) {
                        divisor = 1;
                    }
                    --digit;
                }
                ++column;
            }
        }

    }
}
}
