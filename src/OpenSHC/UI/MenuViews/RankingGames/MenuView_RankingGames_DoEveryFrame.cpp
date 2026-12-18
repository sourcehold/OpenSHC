#include "../RankingGames.func.hpp"

#include "OpenSHC/Global.func.hpp"
#include "OpenSHC/OS.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuViews/Campaign.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/Skirmish/Enums/LeaderBoardFilter.hpp"
#include "OpenSHC/Game/Skirmish/Enums/LeaderBoardSortColumn.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Rendering/Colors/BGR24.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/GameLanguage.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_00ed27a0.hpp"
#include "OpenSHC/Globals/DAT_00ed3124.hpp"
#include "OpenSHC/Globals/DAT_MissionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_MouseState.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_SkMasters2Data.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/INT_00eb9b60.hpp"
#include "OpenSHC/Globals/INT_00ed3120.hpp"
#include "OpenSHC/Globals/INT_ARRAY_00eb96d8.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        using OpenSHC::IO::SkMasterDataEntry;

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
            MACRO_CALL(OpenSHC::UI::MenuViews::Campaign_Func::RenderGfxHelperUnk)(0, 0, 0);
            DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::PencilRenderCore_Func::drawBorderedBoxWithBlendedBackground,
                DAT_PencilRenderCore::ptr)(DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 16,
                DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 12, 768, 576);
            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::PencilRenderCore_Func::drawHeaderTextBanner,
                DAT_PencilRenderCore::ptr)(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_MASTERS, 0,
                DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 16,
                DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 12, 768, 576);
            int y = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 138;
            int numberY = y + 8;
            int separatorY = y + 12;
            int dateY = y + 24;
            int row = 0;
            int nameY = y + 4;
            int iconY = y - 5;
            int boxBottom = y + 41;
            int boxTop = y - 6;
            for (; row < 8; row++) {
                int x = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth;
                int const left = x + 24;
                if (mouseX < left || mouseX >= left + 730 || mouseY < boxTop || mouseY >= boxBottom
                    || INT_00ed3120::instance + row >= INT_00eb9b60::instance) {
                    x += 40;
                    // even rows and odd rows alternate the background ((row & 1) == 0 and row % 2 == 0 do not match)
                    if (row == (row & ~1)) {
                        MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGMWithBlending,
                            DAT_TextureRenderCoreObject::ptr)(
                            OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 728, x - 16, iconY, 14);
                    } else {
                        MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGMWithBlending,
                            DAT_TextureRenderCoreObject::ptr)(
                            OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 729, x - 16, iconY, 14);
                    }
                } else {
                    x += 40;
                    hoveredRow = row;
                    if (row == (row & ~1)) {
                        MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGMWithBlending,
                            DAT_TextureRenderCoreObject::ptr)(
                            OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 749, x - 16, iconY, 14);
                    } else {
                        MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGMWithBlending,
                            DAT_TextureRenderCoreObject::ptr)(
                            OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, 750, x - 16, iconY, 14);
                    }
                }
                if (INT_00ed3120::instance + row >= INT_00eb9b60::instance) {
                    boxTop += 47;
                    boxBottom += 47;
                    nameY += 47;
                    dateY += 47;
                    separatorY += 47;
                    iconY += 47;
                    y += 47;
                    numberY += 47;
                    continue;
                }
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                    INT_00ed3120::instance + row + 1, x + 5, numberY, OpenSHC::Text::TTA_CENTER,
                    OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
                SkMasterDataEntry& entry
                    = DAT_SkMasters2Data::instance.entries[INT_ARRAY_00eb96d8::instance[INT_00ed3120::instance + row]];
                x += 38;
                if (entry.score == 0) {
                    char* const name = MACRO_CALL(OpenSHC::Global_Func::GetStringBasedOnHardcodedMaps)(
                        entry.mapName, &hardcodedMapGroup0);
                    if (MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::computeTextWidth, DAT_TextManagerObject::ptr)(name, 18)
                        > 160) {
                        char* const longName = MACRO_CALL(OpenSHC::Global_Func::GetStringBasedOnHardcodedMaps)(
                            entry.mapName, &hardcodedMapGroup2);
                        // field_0x30: the next multiline text stays on one line, cut by character
                        // (renderMultilineTextUnk and getWordStartingFromPos read it)
                        DAT_TextManagerObject::instance.field_0x30 = TRUE;
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderMultilineText5Unk, DAT_TextManagerObject::ptr)(
                            longName, x, nameY, 145, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, 0);
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen,
                            DAT_TextManagerObject::ptr)(s___005ab7a8, x + 145, nameY, OpenSHC::Text::TTA_LEFT,
                            OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                    } else {
                        char* const shortName = MACRO_CALL(OpenSHC::Global_Func::GetStringBasedOnHardcodedMaps)(
                            entry.mapName, &hardcodedMapGroup1);
                        DAT_TextManagerObject::instance.field_0x30 = TRUE;
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderMultilineText5Unk, DAT_TextManagerObject::ptr)(
                            shortName, x, nameY, 160, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, 0);
                    }
                }
                if (entry.score != 0) {
                    char* const trail = MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_TRAIL_NAMES_CRU, entry.score);
                    MACRO_CALL(OpenSHC::OS_Func::_sprintf)(trailName, s__s__005ab7a0, trail);
                    int const width = MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextManager_Func::computeTextWidth, DAT_TextManagerObject::ptr)(trailName, 18);
                    DAT_TextManagerObject::instance.field_0x30 = TRUE;
                    if (width > 160) {
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderMultilineText5Unk, DAT_TextManagerObject::ptr)(
                            trailName, x, nameY, 145, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, 0);
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen,
                            DAT_TextManagerObject::ptr)(s___005ab7a8, x + 145, nameY, OpenSHC::Text::TTA_LEFT,
                            OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                    } else {
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderMultilineText5Unk, DAT_TextManagerObject::ptr)(
                            trailName, x, nameY, 155, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, 0);
                    }
                }
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                    entry.localTimeDay, x, dateY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 19,
                    FALSE, 0);
                int const month = entry.localTimeMonth - 1;
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_MONTHS, month),
                    x + 4, dateY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 19, TRUE, 0);
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                    entry.localTimeYear, x + 8, dateY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF,
                    19, TRUE, 0);
                int const minutes = entry.gameDurationInMinutes % 60;
                if (minutes < 10) {
                    MACRO_CALL(OpenSHC::OS_Func::_sprintf)(
                        durationText, s__d_0_d_005ab798, entry.gameDurationInMinutes / 60, minutes);
                } else {
                    MACRO_CALL(OpenSHC::OS_Func::_sprintf)(
                        durationText, s__d_d_005ab790, entry.gameDurationInMinutes / 60, minutes);
                }
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    durationText, x + 120, dateY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 19,
                    FALSE, 0);
                x += 171;
                int playerStep = 37;
                int separatorStep = 17;
                // array1 holds each player's team (0: none, 1 to 4), aiArray the AI character of each player
                // eight players and no teams: draw them a little closer together
                // (a loop summing the teams compiles to the same instructions but moves three stack slots)
                if (entry.activePlayerCount == 8
                    && entry.array1[8] + entry.array1[7] + entry.array1[6] + entry.array1[5] + entry.array1[4]
                            + entry.array1[3] + entry.array1[2] + entry.array1[1]
                        == 0) {
                    playerStep = 36;
                    separatorStep = 16;
                }
                MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                    DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 719, x, y);
                if (entry.lordType == 0) {
                    MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                        DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 717, x, y);
                } else {
                    MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                        DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 718, x, y);
                }
                if (entry.results.finalDateOfDeathInMonths[1] != 0) {
                    MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                        DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 665, x + 22, y);
                }
                x += playerStep;
                int drawn = 1;
                int lordTeam = entry.array1[1];
                if (lordTeam == 0) {
                    lordTeam = -1;
                }
                // one counter for the three player loops (one stack slot, the heaviest)
                int player;
                // the search index is tested after the loop; a found flag instead changes the comparisons
                int i;
                for (i = 2; i <= entry.activePlayerCount; i++) {
                    if (entry.array1[i] == lordTeam) {
                        break;
                    }
                }
                if (i <= entry.activePlayerCount) {
                    for (player = 2; player <= entry.activePlayerCount; player++) {
                        if (entry.array1[player] == lordTeam) {
                            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                                DAT_TextureRenderCoreObject::ptr)(
                                OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, player + 718, x, y);
                            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                                DAT_TextureRenderCoreObject::ptr)(
                                OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, entry.aiArray[player] + 700, x, y);
                            if (entry.results.finalDateOfDeathInMonths[player] != 0) {
                                MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                                    DAT_TextureRenderCoreObject::ptr)(
                                    OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 665, x + 22, y);
                            }
                            x += playerStep;
                            drawn++;
                        }
                    }
                    if (drawn < entry.activePlayerCount) {
                        MACRO_CALL_MEMBER(
                            OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM, DAT_TextureRenderCoreObject::ptr)(
                            OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 727, x, separatorY);
                        x += separatorStep;
                    }
                } else {
                    MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                        DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 727, x, separatorY);
                    x += separatorStep;
                }
                for (int team = 1; team <= 4; team++) {
                    if (team == lordTeam) {
                        continue;
                    }
                    // is any player in this team? (index kept past the loop, as above)
                    int j;
                    for (j = 2; j <= entry.activePlayerCount; j++) {
                        if (entry.array1[j] == team) {
                            break;
                        }
                    }
                    if (j > entry.activePlayerCount) {
                        continue;
                    }
                    for (player = 2; player <= entry.activePlayerCount; player++) {
                        if (entry.array1[player] == team) {
                            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                                DAT_TextureRenderCoreObject::ptr)(
                                OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, player + 718, x, y);
                            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                                DAT_TextureRenderCoreObject::ptr)(
                                OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, entry.aiArray[player] + 700, x, y);
                            if (entry.results.finalDateOfDeathInMonths[player] != 0) {
                                MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                                    DAT_TextureRenderCoreObject::ptr)(
                                    OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 665, x + 22, y);
                            }
                            x += playerStep;
                            drawn++;
                        }
                    }
                    if (drawn >= entry.activePlayerCount) {
                        break;
                    }
                    MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                        DAT_TextureRenderCoreObject::ptr)(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 727, x, separatorY);
                    x += separatorStep;
                }
                if (drawn < entry.activePlayerCount) {
                    for (player = 2; player <= entry.activePlayerCount; player++) {
                        if (entry.array1[player] == 0) {
                            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                                DAT_TextureRenderCoreObject::ptr)(
                                OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, player + 718, x, y);
                            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                                DAT_TextureRenderCoreObject::ptr)(
                                OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, entry.aiArray[player] + 700, x, y);
                            if (entry.results.finalDateOfDeathInMonths[player] != 0) {
                                MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                                    DAT_TextureRenderCoreObject::ptr)(
                                    OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 665, x + 22, y);
                            }
                            x += playerStep;
                            drawn++;
                            if (drawn >= entry.activePlayerCount) {
                                break;
                            }
                            MACRO_CALL_MEMBER(OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM,
                                DAT_TextureRenderCoreObject::ptr)(
                                OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 727, x, separatorY);
                            x += separatorStep;
                        }
                    }
                }
                int const scoreX = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 665;
                if (entry.aliveArray[1] != 0) {
                    MACRO_CALL_MEMBER(
                        OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM, DAT_TextureRenderCoreObject::ptr)(
                        OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS3, 139, scoreX - 8, separatorY);
                } else {
                    MACRO_CALL_MEMBER(
                        OpenSHC::UI::Drawing::TextureRenderCore_Func::renderGM, DAT_TextureRenderCoreObject::ptr)(
                        OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 665, scoreX - 6, numberY);
                }
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                    entry.skMasterScore, scoreX + 14, numberY, OpenSHC::Text::TTA_LEFT,
                    OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
                boxTop += 47;
                boxBottom += 47;
                nameY += 47;
                dateY += 47;
                separatorY += 47;
                iconY += 47;
                y += 47;
                numberY += 47;
            }
            if (hoveredRow != -1) {
                // "Left Click a game for more information or Right Click to Delete"
                int const hintY = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 522;
                int const hintX = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 450;
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderMultilineText5Unk, DAT_TextManagerObject::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_MASTERS, 5),
                    hintX, hintY, 300, OpenSHC::Rendering::Colors::COL_CCFAFF, 18, 0);
                SkMasterDataEntry& hovered
                    = DAT_SkMasters2Data::instance
                          .entries[INT_ARRAY_00eb96d8::instance[INT_00ed3120::instance + hoveredRow]];
                // score holds the Crusader Trail mission: 1 to 50 is the first trail, 51 to 80 the second, from 81
                // the third
                if (hovered.score != 0) {
                    if (hovered.score >= 81) {
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen,
                            DAT_TextManagerObject::ptr)(s_3___005ab788,
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 175,
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 522, OpenSHC::Text::TTA_LEFT,
                            OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2,
                            DAT_TextManagerObject::ptr)(hovered.score - 80,
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 175,
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 522, OpenSHC::Text::TTA_LEFT,
                            OpenSHC::Rendering::Colors::COL_CCFAFF, 18, TRUE, 0);
                    } else if (hovered.score >= 51) {
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen,
                            DAT_TextManagerObject::ptr)(s_2___005ab780,
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 175,
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 522, OpenSHC::Text::TTA_LEFT,
                            OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2,
                            DAT_TextManagerObject::ptr)(hovered.score - 50,
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 175,
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 522, OpenSHC::Text::TTA_LEFT,
                            OpenSHC::Rendering::Colors::COL_CCFAFF, 18, TRUE, 0);
                    } else {
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen,
                            DAT_TextManagerObject::ptr)(s_1___005ab778,
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 175,
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 522, OpenSHC::Text::TTA_LEFT,
                            OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2,
                            DAT_TextManagerObject::ptr)(hovered.score,
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 175,
                            DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 522, OpenSHC::Text::TTA_LEFT,
                            OpenSHC::Rendering::Colors::COL_CCFAFF, 18, TRUE, 0);
                    }
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        s___005ab5d4, DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 176,
                        DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 522, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_CCFAFF, 18, TRUE, 0);
                    MACRO_CALL(OpenSHC::OS_Func::_sprintf)(trailName, s__s__005ab7a0,
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_TRAIL_NAMES_CRU, hovered.score));
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        trailName, DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 225,
                        DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 522, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                }
            }
            if (INT_00eb9b60::instance > 0) {
                // "Games"
                int const gamesY = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 550;
                int const gamesX = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 175;
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, 11),
                    gamesX, gamesY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    s___005a745c, DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 176,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 550, OpenSHC::Text::TTA_LEFT,
                    OpenSHC::Rendering::Colors::COL_CCFAFF, 17, TRUE, 0);
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                    INT_00eb9b60::instance, DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 182,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 550, OpenSHC::Text::TTA_LEFT,
                    OpenSHC::Rendering::Colors::COL_CCFAFF, 17, TRUE, 0);
            }
            if (INT_00eb9b60::instance == 0) {
                // "No Games Found"
                int const noGamesY = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 550;
                int const noGamesX = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 175;
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, 10),
                    noGamesX, noGamesY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
            }
            // DAT_00ed27a0 is the button under the mouse, stored by MenuItemRenderFunction_RankingGames_Main (0: none):
            // 30 and 31 the filter headers, 20 to 23 the column headers (the action handler sorts by button - 19)
            if (DAT_00ed27a0::instance != 0) {
                if (DAT_00ed27a0::instance == 30) {
                    int const textY = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 100;
                    int const textX = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 250;
                    if (DAT_00ed3124::instance == OpenSHC::Game::Skirmish::Enums::LBF_CRUSADER_TRAIL_ONLY) {
                        // "Turn off"
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                                DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, 12),
                            textX, textY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE,
                            0);
                        // "Crusader Trail Only"
                        int const trailOnlyY = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 100;
                        int const trailOnlyX = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 254;
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                                DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, 8),
                            trailOnlyX, trailOnlyY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 17,
                            TRUE, 0);
                    } else {
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                                DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, 8),
                            textX, textY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE,
                            0);
                    }
                }
                if (DAT_00ed27a0::instance == 31) {
                    // "Turn off" (when the filter is on) and "Custom Games Only"; y is named ahead of x for every call
                    // here as well, x is one variable for all of them
                    int textX;
                    if (DAT_00ed3124::instance == OpenSHC::Game::Skirmish::Enums::LBF_CUSTOM_GAMES_ONLY) {
                        if (DAT_TextManagerObject::instance.gameLanguage == OpenSHC::Text::GL_FRENCH) {
                            int const turnOffY = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 100;
                            textX = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 200;
                            MACRO_CALL_MEMBER(
                                OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                                    DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, 12),
                                textX, turnOffY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 17,
                                FALSE, 0);
                            textX = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 204;
                        } else {
                            int const turnOffY = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 100;
                            textX = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 250;
                            MACRO_CALL_MEMBER(
                                OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                                    DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, 12),
                                textX, turnOffY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 17,
                                FALSE, 0);
                            textX = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 254;
                        }
                        int const customGamesY = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 100;
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                                DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, 9),
                            textX, customGamesY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 17,
                            TRUE, 0);
                    } else {
                        int const customGamesY = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 100;
                        textX = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 250;
                        MACRO_CALL_MEMBER(
                            OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                            MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                                DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, 9),
                            textX, customGamesY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 17,
                            FALSE, 0);
                    }
                }
                // a column header: "Sort by" and the column's name, 2 "Score", 3 "Map Name", 5 "Time Played" or
                // 4 "Date"
                if ((int)DAT_00ed27a0::instance < 30) {
                    int const sortedByY = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 100;
                    int const sortedByX = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 250;
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, 1),
                        sortedByX, sortedByY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 17,
                        FALSE, 0);
                    int textIndex = 2;
                    if (DAT_00ed27a0::instance == 21) {
                        textIndex = 3;
                    } else if (DAT_00ed27a0::instance == 22) {
                        textIndex = 5;
                    } else if (DAT_00ed27a0::instance == 23) {
                        textIndex = 4;
                    }
                    int const columnY = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 100;
                    int const columnX = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 255;
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, textIndex),
                        columnX, columnY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, TRUE, 0);
                }
            }
            if (DAT_00ed27a0::instance == 0) {
                // "Sorted by"
                int const sortedByY2 = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 100;
                int const sortedByX2 = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 250;
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, 0),
                    sortedByX2, sortedByY2, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, FALSE,
                    0);
                // the column's name, as above
                int textIndex = 2;
                if (DAT_MissionDefinedData::instance.sortColumn == OpenSHC::Game::Skirmish::Enums::LBSC_MISSION) {
                    textIndex = 3;
                } else if (DAT_MissionDefinedData::instance.sortColumn
                    == OpenSHC::Game::Skirmish::Enums::LBSC_DURATION) {
                    textIndex = 5;
                } else if (DAT_MissionDefinedData::instance.sortColumn == OpenSHC::Game::Skirmish::Enums::LBSC_DATE) {
                    textIndex = 4;
                }
                int const columnY2 = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 100;
                int const columnX2 = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 255;
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKMASTERS, textIndex),
                    columnX2, columnY2, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 17, TRUE, 0);
            }
            DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
        }

    }
}
}
