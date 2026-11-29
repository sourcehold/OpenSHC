#include "../RankingGames.func.hpp"

#include "OpenSHC/Global.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Rendering.func.hpp"
#include "OpenSHC/UI/Rendering/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Rendering/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Rendering/Colors/BGR24.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/GameLanguage.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_00ed27a0.hpp"
#include "OpenSHC/Globals/DAT_00ed3124.hpp"
#include "OpenSHC/Globals/DAT_MissionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_SkMasters2DataArray.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/INT_00eb9b60.hpp"
#include "OpenSHC/Globals/INT_00ed3120.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00eb96d8.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        using OpenSHC::DE::SHCDE::eGM;
        using OpenSHC::DE::SHCDE::eTextSections;
        using OpenSHC::IO::Graphics::GmID;
        using OpenSHC::Rendering::Colors::BGR24;
        using OpenSHC::Rendering::Enums::RenderTarget;
        using OpenSHC::Text::GameLanguage;
        using OpenSHC::Text::TextAlignment;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x004DFB90
        void RankingGames::MenuView_RankingGames_DoEveryFrame()
        {
            int hardcodedMapGroup0;
            int hardcodedMapGroup1;
            int hardcodedMapGroup2;
            char durationText[32];
            char trailName[64];
            int const mouseX = DAT_MouseState::instance.screenSpaceX;
            int const mouseY = DAT_MouseState::instance.screenSpaceY;
            int hoveredRow = -1;
            MACRO_CALL(OpenSHC::UI::Rendering_Func::RenderGfxHelperUnk)(0, 0, 0);
            DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::PencilRenderCore_Func::drawBorderedBoxWithBlendedBackground,
                DAT_PencilRenderCore::ptr)(DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0x10,
                DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0xc, 0x300, 0x240);
            MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::PencilRenderCore_Func::drawHeaderTextBanner,
                DAT_PencilRenderCore::ptr)(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_MASTERS, 0,
                DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0x10,
                DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0xc, 0x300, 0x240);
            int y = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x8a;
            int numberY = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x92;
            int separatorY = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x96;
            int dateY = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0xa2;
            int nameY = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x8e;
            int iconY = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x85;
            int boxBottom = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0xb3;
            int boxTop = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x84;
            for (int row = 0; row < 8; row++) {
                int const left = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth;
                if (mouseX < left + 0x18 || mouseX >= left + 0x2f2 || mouseY < boxTop || mouseY >= boxBottom
                    || INT_00ed3120::instance + row >= INT_00eb9b60::instance) {
                    if ((row & 0xfffffffe) == row) {
                        MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending,
                            DAT_TextureRenderCoreObject::ptr)(
                            OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 0x2d8, left + 0x18, iconY, 0xe);
                    } else {
                        MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending,
                            DAT_TextureRenderCoreObject::ptr)(
                            OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 0x2d9, left + 0x18, iconY, 0xe);
                    }
                } else {
                    hoveredRow = row;
                    if ((row & 0xfffffffe) == row) {
                        MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending,
                            DAT_TextureRenderCoreObject::ptr)(
                            OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 0x2ed, left + 0x18, iconY, 0xe);
                    } else {
                        MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending,
                            DAT_TextureRenderCoreObject::ptr)(
                            OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 0x2ee, left + 0x18, iconY, 0xe);
                    }
                }
                if (INT_00ed3120::instance + row < INT_00eb9b60::instance) {
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2,
                        DAT_TextManagerObject::ptr)(INT_00ed3120::instance + row + 1, left + 0x2d, numberY,
                        OpenSHC::Text::TTA_CENTER, 0xccfaff, 0x11, FALSE, 0);
                    SkMasterDataEntry& entry
                        = DAT_SkMasters2DataArray::instance[INT_ARRAY_00eb96d8::instance[INT_00ed3120::instance + row]];
                    int x = left + 0x4e;
                    if (entry.score == 0) {
                        char* const name = MACRO_CALL(OpenSHC::Global_Func::GetStringBasedOnHardcodedMaps)(
                            entry.mapName, &hardcodedMapGroup0);
                        if (MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::computeTextWidth,
                                DAT_TextManagerObject::ptr)(name, 0x12)
                            > 0xa0) {
                            char* const longName = MACRO_CALL(OpenSHC::Global_Func::GetStringBasedOnHardcodedMaps)(
                                entry.mapName, &hardcodedMapGroup2);
                            DAT_TextManagerObject::instance.field_0x30 = 1;
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderMultilineText5Unk,
                                DAT_TextManagerObject::ptr)(longName, x, nameY, 0x91, 0xccfaff, 0x12, 0);
                            MACRO_CALL_MEMBER(
                                OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                                "...", x + 0x91, nameY, OpenSHC::Text::TTA_LEFT, 0xccfaff, 0x12, FALSE, 0);
                        } else {
                            char* const shortName = MACRO_CALL(OpenSHC::Global_Func::GetStringBasedOnHardcodedMaps)(
                                entry.mapName, &hardcodedMapGroup1);
                            DAT_TextManagerObject::instance.field_0x30 = 1;
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderMultilineText5Unk,
                                DAT_TextManagerObject::ptr)(shortName, x, nameY, 0xa0, 0xccfaff, 0x12, 0);
                        }
                    }
                    if (entry.score != 0) {
                        char* const trail
                            = MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                                DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_TRAIL_NAMES_CRU, entry.score);
                        MACRO_CALL(OpenSHC::OS_Func::_sprintf)(trailName, "\"%s\"", trail);
                        int const width = MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::computeTextWidth,
                            DAT_TextManagerObject::ptr)(trailName, 0x12);
                        DAT_TextManagerObject::instance.field_0x30 = 1;
                        if (width > 0xa0) {
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderMultilineText5Unk,
                                DAT_TextManagerObject::ptr)(trailName, x, nameY, 0x91, 0xccfaff, 0x12, 0);
                            MACRO_CALL_MEMBER(
                                OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                                "...", x + 0x91, nameY, OpenSHC::Text::TTA_LEFT, 0xccfaff, 0x12, FALSE, 0);
                        } else {
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderMultilineText5Unk,
                                DAT_TextManagerObject::ptr)(trailName, x, nameY, 0x9b, 0xccfaff, 0x12, 0);
                        }
                    }
                    MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                        entry.localTimeDay, x, dateY, OpenSHC::Text::TTA_LEFT, 0xccfaff, 0x13, FALSE, 0);
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset, DAT_TextManagerObject::ptr)(
                            OpenSHC::DE::SHCDE::TEXT_MONTHS, (int)(entry.localTimeMonth - 1)),
                        x + 4, dateY, OpenSHC::Text::TTA_LEFT, 0xccfaff, 0x13, TRUE, 0);
                    MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                        entry.localTimeYear, x + 8, dateY, OpenSHC::Text::TTA_LEFT, 0xccfaff, 0x13, TRUE, 0);
                    int const minutes = entry.gameDurationInMinutes % 60;
                    if (minutes < 10) {
                        MACRO_CALL(OpenSHC::OS_Func::_sprintf)(
                            durationText, "%d:0%d", entry.gameDurationInMinutes / 60, minutes);
                    } else {
                        MACRO_CALL(OpenSHC::OS_Func::_sprintf)(
                            durationText, "%d:%d", entry.gameDurationInMinutes / 60, minutes);
                    }
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        durationText, x + 0x78, dateY, OpenSHC::Text::TTA_LEFT, 0xccfaff, 0x13, FALSE, 0);
                    x = x + 0xab;
                    int playerStep = 0x25;
                    int separatorStep = 0x11;
                    if (entry.activePlayerCount == 8
                        && entry.array1[8] + entry.array1[7] + entry.array1[6] + entry.array1[5] + entry.array1[4]
                                + entry.array1[3] + entry.array1[2] + entry.array1[1]
                            == 0) {
                        playerStep = 0x24;
                        separatorStep = 0x10;
                    }
                    MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                        DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 0x2cf, x, y);
                    if (entry.lordType == 0) {
                        MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                            DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 0x2cd, x, y);
                    } else {
                        MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                            DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 0x2ce, x, y);
                    }
                    if (entry.results.finalDateOfDeathInMonths[1] != 0) {
                        MACRO_CALL_MEMBER(
                            OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM, DAT_TextureRenderCoreObject::ptr)(
                            OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 0x299, x + 0x16, y);
                    }
                    x = x + playerStep;
                    int lordTeam = entry.array1[1];
                    int drawn = 1;
                    if (lordTeam == 0) {
                        lordTeam = -1;
                    }
                    int i;
                    for (i = 2; i <= entry.activePlayerCount; i++) {
                        if (entry.array1[i] == lordTeam) {
                            break;
                        }
                    }
                    if (i <= entry.activePlayerCount) {
                        for (int player = 2; player <= entry.activePlayerCount; player++) {
                            if (entry.array1[player] == lordTeam) {
                                MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                                    DAT_TextureRenderCoreObject::ptr)(
                                    OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, player + 0x2ce, x, y);
                                MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                                    DAT_TextureRenderCoreObject::ptr)(
                                    OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, (int)(entry.aiArray[player] + 700), x, y);
                                if (entry.results.finalDateOfDeathInMonths[player] != 0) {
                                    MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                                        DAT_TextureRenderCoreObject::ptr)(
                                        OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 0x299, x + 0x16, y);
                                }
                                x = x + playerStep;
                                drawn = drawn + 1;
                            }
                        }
                        if (drawn < entry.activePlayerCount) {
                            MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                                DAT_TextureRenderCoreObject::ptr)(
                                OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 0x2d7, x, separatorY);
                            x = x + separatorStep;
                        }
                    } else {
                        MACRO_CALL_MEMBER(
                            OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM, DAT_TextureRenderCoreObject::ptr)(
                            OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 0x2d7, x, separatorY);
                        x = x + separatorStep;
                    }
                    for (int team = 1; team <= 4; team++) {
                        if (team == lordTeam) {
                            continue;
                        }
                        int j;
                        for (j = 2; j <= entry.activePlayerCount; j++) {
                            if (entry.array1[j] == team) {
                                break;
                            }
                        }
                        if (j > entry.activePlayerCount) {
                            continue;
                        }
                        for (int player = 2; player <= entry.activePlayerCount; player++) {
                            if (entry.array1[player] == team) {
                                MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                                    DAT_TextureRenderCoreObject::ptr)(
                                    OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, player + 0x2ce, x, y);
                                MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                                    DAT_TextureRenderCoreObject::ptr)(
                                    OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, (int)(entry.aiArray[player] + 700), x, y);
                                if (entry.results.finalDateOfDeathInMonths[player] != 0) {
                                    MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                                        DAT_TextureRenderCoreObject::ptr)(
                                        OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 0x299, x + 0x16, y);
                                }
                                x = x + playerStep;
                                drawn = drawn + 1;
                            }
                        }
                        if (drawn >= entry.activePlayerCount) {
                            break;
                        }
                        MACRO_CALL_MEMBER(
                            OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM, DAT_TextureRenderCoreObject::ptr)(
                            OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 0x2d7, x, separatorY);
                        x = x + separatorStep;
                    }
                    if (drawn < entry.activePlayerCount) {
                        for (int player = 2; player <= entry.activePlayerCount; player++) {
                            if (entry.array1[player] == 0) {
                                MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                                    DAT_TextureRenderCoreObject::ptr)(
                                    OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, player + 0x2ce, x, y);
                                MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                                    DAT_TextureRenderCoreObject::ptr)(
                                    OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, (int)(entry.aiArray[player] + 700), x, y);
                                if (entry.results.finalDateOfDeathInMonths[player] != 0) {
                                    MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                                        DAT_TextureRenderCoreObject::ptr)(
                                        OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 0x299, x + 0x16, y);
                                }
                                x = x + playerStep;
                                drawn = drawn + 1;
                                if (drawn >= entry.activePlayerCount) {
                                    break;
                                }
                                MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                                    DAT_TextureRenderCoreObject::ptr)(
                                    OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 0x2d7, x, separatorY);
                                x = x + separatorStep;
                            }
                        }
                    }
                    int const scoreX = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0x299;
                    if (entry.aliveArray[1] != 0) {
                        MACRO_CALL_MEMBER(
                            OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM, DAT_TextureRenderCoreObject::ptr)(
                            OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS3, 0x8b, scoreX - 8, separatorY);
                    } else {
                        MACRO_CALL_MEMBER(
                            OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM, DAT_TextureRenderCoreObject::ptr)(
                            OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 0x299, scoreX - 6, numberY);
                    }
                    MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                        entry.skMasterScore, scoreX + 0xe, numberY, OpenSHC::Text::TTA_LEFT, 0xccfaff, 0x11, FALSE, 0);
                }
                boxTop = boxTop + 0x2f;
                boxBottom = boxBottom + 0x2f;
                nameY = nameY + 0x2f;
                dateY = dateY + 0x2f;
                separatorY = separatorY + 0x2f;
                iconY = iconY + 0x2f;
                y = y + 0x2f;
                numberY = numberY + 0x2f;
            }
            if (hoveredRow != -1) {
                /*
                  added by script: "Left Click a game for more information or Right Click to   Delete"
                 */
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderMultilineText5Unk, DAT_TextManagerObject::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_MASTERS, 5),
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0x1c2,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x20a, 300, 0xccfaff, 0x12, 0);
                SkMasterDataEntry& hovered
                    = DAT_SkMasters2DataArray::instance[INT_ARRAY_00eb96d8::instance[INT_00ed3120::instance
                        + hoveredRow]];
                if (hovered.score != 0) {
                    if (hovered.score >= 0x51) {
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)("3 / ",
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xaf,
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x20a, OpenSHC::Text::TTA_LEFT,
                            0xccfaff, 0x12, FALSE, 0);
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2,
                            DAT_TextManagerObject::ptr)(hovered.score - 0x50,
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xaf,
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x20a, OpenSHC::Text::TTA_LEFT,
                            0xccfaff, 0x12, TRUE, 0);
                    } else if (hovered.score >= 0x33) {
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)("2 / ",
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xaf,
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x20a, OpenSHC::Text::TTA_LEFT,
                            0xccfaff, 0x12, FALSE, 0);
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2,
                            DAT_TextManagerObject::ptr)(hovered.score - 0x32,
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xaf,
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x20a, OpenSHC::Text::TTA_LEFT,
                            0xccfaff, 0x12, TRUE, 0);
                    } else {
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)("1 / ",
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xaf,
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x20a, OpenSHC::Text::TTA_LEFT,
                            0xccfaff, 0x12, FALSE, 0);
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2,
                            DAT_TextManagerObject::ptr)(hovered.score,
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xaf,
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x20a, OpenSHC::Text::TTA_LEFT,
                            0xccfaff, 0x12, TRUE, 0);
                    }
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        ".", DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xb0,
                        DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x20a, OpenSHC::Text::TTA_LEFT,
                        0xccfaff, 0x12, TRUE, 0);
                    MACRO_CALL(OpenSHC::OS_Func::_sprintf)(trailName, "\"%s\"",
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_TRAIL_NAMES_CRU, hovered.score));
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        trailName, DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xe1,
                        DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x20a, OpenSHC::Text::TTA_LEFT,
                        0xccfaff, 0x12, FALSE, 0);
                }
            }
            if (INT_00eb9b60::instance > 0) {
                /*
                  added by script: "Games"
                 */
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, 0xb),
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xaf,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x226, OpenSHC::Text::TTA_LEFT, 0xccfaff,
                    0x11, FALSE, 0);
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(":",
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xb0,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x226, OpenSHC::Text::TTA_LEFT, 0xccfaff,
                    0x11, TRUE, 0);
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                    INT_00eb9b60::instance, DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xb6,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x226, OpenSHC::Text::TTA_LEFT, 0xccfaff,
                    0x11, TRUE, 0);
            }
            if (INT_00eb9b60::instance == 0) {
                /*
                  added by script: "No Games Found"
                 */
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, 10),
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xaf,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x226, OpenSHC::Text::TTA_LEFT, 0xccfaff,
                    0x11, FALSE, 0);
            }
            if (DAT_00ed27a0::instance != 0) {
                if (DAT_00ed27a0::instance == 0x1e) {
                    if (DAT_00ed3124::instance == 1) {
                        /*
                          added by script: "Turn off"
                         */
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                                DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, 0xc),
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xfa,
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 100, OpenSHC::Text::TTA_LEFT,
                            0xccfaff, 0x11, FALSE, 0);
                        /*
                          added by script: "Crusader Trail Only"
                         */
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                                DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, 8),
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xfe,
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 100, OpenSHC::Text::TTA_LEFT,
                            0xccfaff, 0x11, TRUE, 0);
                    } else {
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                                DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, 8),
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xfa,
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 100, OpenSHC::Text::TTA_LEFT,
                            0xccfaff, 0x11, FALSE, 0);
                    }
                }
                if (DAT_00ed27a0::instance == 0x1f) {
                    if (DAT_00ed3124::instance == 2) {
                        int textX;
                        if (DAT_TextManagerObject::instance.gameLanguage == OpenSHC::Text::GL_FRENCH) {
                            /*
                              added by script: "Turn off"
                             */
                            MACRO_CALL_MEMBER(
                                OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                                    DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, 0xc),
                                DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 200,
                                DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 100, OpenSHC::Text::TTA_LEFT,
                                0xccfaff, 0x11, FALSE, 0);
                            textX = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xcc;
                        } else {
                            /*
                              added by script: "Turn off"
                             */
                            MACRO_CALL_MEMBER(
                                OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                                    DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, 0xc),
                                DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xfa,
                                DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 100, OpenSHC::Text::TTA_LEFT,
                                0xccfaff, 0x11, FALSE, 0);
                            textX = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xfe;
                        }
                        /*
                          added by script: "Custom Games Only"
                         */
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                                DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, 9),
                            textX, DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 100,
                            OpenSHC::Text::TTA_LEFT, 0xccfaff, 0x11, TRUE, 0);
                    } else {
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                                DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, 9),
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xfa,
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 100, OpenSHC::Text::TTA_LEFT,
                            0xccfaff, 0x11, FALSE, 0);
                    }
                }
                if ((int)DAT_00ed27a0::instance < 0x1e) {
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, 1),
                        DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xfa,
                        DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 100, OpenSHC::Text::TTA_LEFT, 0xccfaff,
                        0x11, FALSE, 0);
                    int textIndex = 2;
                    if (DAT_00ed27a0::instance == 0x15) {
                        textIndex = 3;
                    } else if (DAT_00ed27a0::instance == 0x16) {
                        textIndex = 5;
                    } else if (DAT_00ed27a0::instance == 0x17) {
                        textIndex = 4;
                    }
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, textIndex),
                        DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xff,
                        DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 100, OpenSHC::Text::TTA_LEFT, 0xccfaff,
                        0x11, TRUE, 0);
                }
            }
            if (DAT_00ed27a0::instance == 0) {
                /*
                  added by script: "Sorted by"
                 */
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, 0),
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xfa,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 100, OpenSHC::Text::TTA_LEFT, 0xccfaff,
                    0x11, FALSE, 0);
                int textIndex = 2;
                if (DAT_MissionDefinedData::instance.sortColumn == 2) {
                    textIndex = 3;
                } else if (DAT_MissionDefinedData::instance.sortColumn == 3) {
                    textIndex = 5;
                } else if (DAT_MissionDefinedData::instance.sortColumn == 4) {
                    textIndex = 4;
                }
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, textIndex),
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xff,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 100, OpenSHC::Text::TTA_LEFT, 0xccfaff,
                    0x11, TRUE, 0);
            }
            DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
        }

    }
}
}
