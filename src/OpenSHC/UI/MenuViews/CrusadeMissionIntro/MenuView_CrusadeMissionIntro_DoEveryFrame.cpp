#include "../CrusadeMissionIntro.func.hpp"

#include "OpenSHC/Game/Skirmish.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Synchrony.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/PencilRenderCore.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuItems/CrusadeMissionIntro.func.hpp"
#include "OpenSHC/UI/MenuViews/Campaign.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/TrailType.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/CHAR_ARRAY_00eb0ab0.hpp"
#include "OpenSHC/Globals/DAT_BlendingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_ButtonBackgroundBlendStrength.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_MissionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_PencilRenderCore.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData2.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/INT_00eb9ae8.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004DDB40
        // FUNCTION: STRONGHOLDCRUSADER 0x004DD7B0
        void CrusadeMissionIntro::MenuView_CrusadeMissionIntro_DoEveryFrame()
        {
            if (!DAT_MissionDefinedData.isCrusadeMissionIntroPrepared) {
                return;
            }
            OpenSHC::UI::MenuViews::Campaign::RenderLoadedGfxInMenuArea(0, 0, 0);
            // the four are read before the tests, as the original does; the campaign data is loaded with them
            int const trailType = DAT_GameCore.currentTrailType;
            int const extremeProgress = DAT_GameCore.extremeTrailProgress;
            int const warchestProgress = DAT_GameCore.warchestTrailProgress;
            int const firstEditionProgress = DAT_GameCore.skirmishTrailProgress;
            // a finished trail shows only its message: three copies, positions in locals (one copy or inline merges)
            if (trailType == OpenSHC::Game::TT_EXTREME) {
                if (extremeProgress >= 20) {
                    int const messageY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 50;
                    int const messageX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 400;
                    // "Crusader Trail Completed!"
                    DAT_TextManagerObject.renderTextToScreen(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE, 6),
                        messageX, messageY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 16,
                        FALSE, 0);
                    return;
                }
            } else if (trailType == OpenSHC::Game::TT_WARCHEST) {
                if (warchestProgress >= 30) {
                    int const messageY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 50;
                    int const messageX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 400;
                    // "Crusader Trail Completed!"
                    DAT_TextManagerObject.renderTextToScreen(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE, 6),
                        messageX, messageY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 16,
                        FALSE, 0);
                    return;
                }
            } else if (trailType == OpenSHC::Game::TT_FIRST_EDITION && firstEditionProgress >= 50) {
                int const messageY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 50;
                int const messageX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 400;
                // "Crusader Trail Completed!"
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE, 6),
                    messageX, messageY, OpenSHC::Text::TTA_CENTER, OpenSHC::Rendering::Colors::COL_CCFAFF, 16, FALSE,
                    0);
                return;
            }
            // avatarX is copied from listX after rowY: copied straight after listX, the border height is read once
            int const listX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 32;
            int rowY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 342;
            int avatarX = listX;
            int const avatarY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 254;
            int teams[10];
            int noLord[10];
            int sorted[10];
            struct Entry {
                int id, unknown4, unknown8;
            } entries[10];
            for (int k = 0; k < countof(sorted); ++k) {
                sorted[k] = 0;
            }
            for (int k = 0; k < countof(noLord); ++k) {
                noLord[k] = 0;
            }
            for (int k = 0; k < countof(teams); ++k) {
                teams[k] = 0;
            }
            if (!DAT_GameCore.gameSuspended) {
                if (trailType == OpenSHC::Game::TT_EXTREME) {
                    OpenSHC::Game::Skirmish::LoadSkirmishCampaignData(extremeProgress);
                } else if (trailType == OpenSHC::Game::TT_WARCHEST) {
                    OpenSHC::Game::Skirmish::LoadSkirmishCampaignData(warchestProgress);
                } else {
                    OpenSHC::Game::Skirmish::LoadSkirmishCampaignData(firstEditionProgress);
                }
            }
            // the map's preview with the keeps
            int const previewX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 568;
            int const previewY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 10;
            if (!INT_00eb9ae8) {
                OpenSHC::UI::MenuItems::CrusadeMissionIntro::ReadMapHeaderFromFile(CHAR_ARRAY_00eb0ab0);
            }
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            DAT_PencilRenderCore.drawBorderedBoxWithBlendedBackground(previewX, previewY, 216, 216);
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            DAT_MinimapViewState.renderMinimapPreview(previewX + 8, previewY + 8);
            for (int i = 0; i < countof(DAT_GameCore.keepPositions); ++i) {
                if (DAT_GameCore.keepPositions[i].x >= 0) {
                    DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
                    if (DAT_GameSynchronyState.playerPositionsArray[i] != -10) {
                        DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2,
                            DAT_GameSynchronyState.playerPositionsArray[i] + 470,
                            DAT_GameCore.keepPositions[i].x + previewX + 5,
                            DAT_GameCore.keepPositions[i].y + previewY + 1);
                    }
                }
            }
            // the lords and the gold
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            DAT_PencilRenderCore.drawBorderedBoxWithBlendedBackground(DAT_WindowAndDirectDraw.mainMenuBorderWidth + 16,
                DAT_WindowAndDirectDraw.mainMenuBorderHeight + 10, 528, 216);
            // the position in locals, y first (inline, the scratch registers rotate from here on)
            int const humanY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 100;
            int const humanX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 32;
            // "Human Lord"
            DAT_TextManagerObject.renderInGameTextWithShadow(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE, 7), humanX,
                humanY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 17, FALSE, 0);
            int const computerY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 140;
            int const computerX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 32;
            // "Computer Lords"
            DAT_TextManagerObject.renderInGameTextWithShadow(
                DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE, 8),
                computerX, computerY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 17, FALSE, 0);
            // the trail type and progress are read again from here on, as the original does
            int multiplier = 1;
            if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_EXTREME) {
                multiplier = 3;
            }
            DAT_TextManagerObject.renderNumberWithShadow(
                DAT_RenderingDefinedData2.field_0x8[(DAT_GameSynchronyState.skirmishCurrentAdvantageBalance
                                                        + DAT_GameSynchronyState.skirmishGameIntensityType * 5)
                        * 2
                    + 12]
                    * multiplier,
                DAT_WindowAndDirectDraw.mainMenuBorderWidth + 280, DAT_WindowAndDirectDraw.mainMenuBorderHeight + 100,
                OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 17, FALSE, 0);
            DAT_TextManagerObject.renderNumberWithShadow(
                DAT_RenderingDefinedData2.field_0x8[(DAT_GameSynchronyState.skirmishCurrentAdvantageBalance
                                                        + DAT_GameSynchronyState.skirmishGameIntensityType * 5)
                        * 2
                    + 13]
                    * multiplier,
                DAT_WindowAndDirectDraw.mainMenuBorderWidth + 280, DAT_WindowAndDirectDraw.mainMenuBorderHeight + 140,
                OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 17, FALSE, 0);
            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 730,
                DAT_WindowAndDirectDraw.mainMenuBorderWidth + 350, DAT_WindowAndDirectDraw.mainMenuBorderHeight + 92);
            DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 730,
                DAT_WindowAndDirectDraw.mainMenuBorderWidth + 350, DAT_WindowAndDirectDraw.mainMenuBorderHeight + 132);
            if (DAT_GameSynchronyState.skirmishGameIntensityType == 2) {
                DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 604,
                    DAT_WindowAndDirectDraw.mainMenuBorderWidth + 500,
                    DAT_WindowAndDirectDraw.mainMenuBorderHeight + 180);
            }
            // the opponents' box
            DAT_PencilRenderCore.drawBorderedBoxWithBlendedBackground(DAT_WindowAndDirectDraw.mainMenuBorderWidth + 16,
                DAT_WindowAndDirectDraw.mainMenuBorderHeight + 238, 768, 288);
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
            // the mission's title: its number, ".", its name; a long name gets the smaller font
            // a copy per trail and font, as in the original (one copy with the font in a local loses the match)
            if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_EXTREME) {
                // "Look Out" (81) to "Ultimate Victory" (100)
                // the name's index in a local (inline, the scratch registers rotate through the title)
                int const nameIndex = DAT_GameCore.extremeTrailProgress + 81;
                if (DAT_TextManagerObject.computeTextWidth(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                               OpenSHC::DE::SHCDE::TEXT_TRAIL_NAMES_CRU, nameIndex),
                        15)
                    > 445) {
                    DAT_TextManagerObject.renderNumberWithShadow(DAT_GameCore.extremeTrailProgress + 1,
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 30,
                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + 30, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 16, FALSE, 0);
                    // "."
                    DAT_TextManagerObject.renderInGameTextWithShadow(s___005ab5d4,
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 31,
                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + 30, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 16, TRUE, 0);
                    // the index and the position in locals (inline, the six arms do not share their tails)
                    int const titleY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 30;
                    int const titleX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 35;
                    int const titleIndex = DAT_GameCore.extremeTrailProgress + 81;
                    DAT_TextManagerObject.renderInGameTextWithShadow(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            OpenSHC::DE::SHCDE::TEXT_TRAIL_NAMES_CRU, titleIndex),
                        titleX, titleY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 16, TRUE,
                        0);
                } else {
                    DAT_TextManagerObject.renderNumberWithShadow(DAT_GameCore.extremeTrailProgress + 1,
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 30,
                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + 30, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 15, FALSE, 0);
                    // "."
                    DAT_TextManagerObject.renderInGameTextWithShadow(s___005ab5d4,
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 31,
                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + 30, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 15, TRUE, 0);
                    int const titleY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 30;
                    int const titleX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 35;
                    int const titleIndex = DAT_GameCore.extremeTrailProgress + 81;
                    DAT_TextManagerObject.renderInGameTextWithShadow(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            OpenSHC::DE::SHCDE::TEXT_TRAIL_NAMES_CRU, titleIndex),
                        titleX, titleY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 15, TRUE,
                        0);
                }
            } else if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_WARCHEST) {
                // "First Step" (51) to "The Big One!" (80)
                int const nameIndex = DAT_GameCore.warchestTrailProgress + 51;
                if (DAT_TextManagerObject.computeTextWidth(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                               OpenSHC::DE::SHCDE::TEXT_TRAIL_NAMES_CRU, nameIndex),
                        15)
                    > 445) {
                    // the war chest's missions go on from the first edition's 50: they are numbered 51 to 80
                    DAT_TextManagerObject.renderNumberWithShadow(DAT_GameCore.warchestTrailProgress + 51,
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 30,
                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + 30, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 16, FALSE, 0);
                    // "."
                    DAT_TextManagerObject.renderInGameTextWithShadow(s___005ab5d4,
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 31,
                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + 30, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 16, TRUE, 0);
                    int const titleY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 30;
                    int const titleX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 35;
                    int const titleIndex = DAT_GameCore.warchestTrailProgress + 51;
                    DAT_TextManagerObject.renderInGameTextWithShadow(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            OpenSHC::DE::SHCDE::TEXT_TRAIL_NAMES_CRU, titleIndex),
                        titleX, titleY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 16, TRUE,
                        0);
                } else {
                    DAT_TextManagerObject.renderNumberWithShadow(DAT_GameCore.warchestTrailProgress + 51,
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 30,
                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + 30, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 15, FALSE, 0);
                    // "."
                    DAT_TextManagerObject.renderInGameTextWithShadow(s___005ab5d4,
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 31,
                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + 30, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 15, TRUE, 0);
                    int const titleY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 30;
                    int const titleX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 35;
                    int const titleIndex = DAT_GameCore.warchestTrailProgress + 51;
                    DAT_TextManagerObject.renderInGameTextWithShadow(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            OpenSHC::DE::SHCDE::TEXT_TRAIL_NAMES_CRU, titleIndex),
                        titleX, titleY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 15, TRUE,
                        0);
                }
            } else {
                // "Arrival" (1) to "Final Victory" (50)
                int const nameIndex = DAT_GameCore.skirmishTrailProgress + 1;
                if (DAT_TextManagerObject.computeTextWidth(DAT_TextManagerObject.getTextStringInGroupAtOffset(
                                                               OpenSHC::DE::SHCDE::TEXT_TRAIL_NAMES_CRU, nameIndex),
                        15)
                    > 445) {
                    DAT_TextManagerObject.renderNumberWithShadow(DAT_GameCore.skirmishTrailProgress + 1,
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 30,
                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + 30, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 16, FALSE, 0);
                    // "."
                    DAT_TextManagerObject.renderInGameTextWithShadow(s___005ab5d4,
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 31,
                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + 30, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 16, TRUE, 0);
                    int const titleY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 30;
                    int const titleX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 35;
                    int const titleIndex = DAT_GameCore.skirmishTrailProgress + 1;
                    DAT_TextManagerObject.renderInGameTextWithShadow(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            OpenSHC::DE::SHCDE::TEXT_TRAIL_NAMES_CRU, titleIndex),
                        titleX, titleY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 16, TRUE,
                        0);
                } else {
                    DAT_TextManagerObject.renderNumberWithShadow(DAT_GameCore.skirmishTrailProgress + 1,
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 30,
                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + 30, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 15, FALSE, 0);
                    // "."
                    DAT_TextManagerObject.renderInGameTextWithShadow(s___005ab5d4,
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 31,
                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + 30, OpenSHC::Text::TTA_LEFT,
                        OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 15, TRUE, 0);
                    int const titleY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 30;
                    int const titleX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 35;
                    int const titleIndex = DAT_GameCore.skirmishTrailProgress + 1;
                    DAT_TextManagerObject.renderInGameTextWithShadow(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(
                            OpenSHC::DE::SHCDE::TEXT_TRAIL_NAMES_CRU, titleIndex),
                        titleX, titleY, OpenSHC::Text::TTA_LEFT, OpenSHC::Rendering::Colors::COL_CCFAFF, 0, 15, TRUE,
                        0);
                }
            }
            // the opponents: players 1 to 8 who take part, sorted by team
            for (int k = 0; k < countof(entries); ++k) {
                entries[k].id = 0;
            }
            int count = 0;
            for (int i = 1; i < countof(DAT_GameSynchronyState.finalResults.active); ++i) {
                if (DAT_GameCore.gameSuspended == 1) {
                    if (!DAT_GameSynchronyState.finalResults.active[i]) {
                        continue;
                    }
                } else if (!DAT_GameCore.gameSuspended && DAT_GameSynchronyState.currentPlayerFullIDArray[i] == -1
                    && !DAT_GameSynchronyState.currentAIArray[i]) {
                    continue;
                }
                entries[count].id = i;
                // the team in each arm, the no-lord arm counts on its own (a shared count: one pointer for the entries)
                if (DAT_GameCore.gameSuspended == 1) {
                    teams[count] = DAT_GameState.mapAndTime.playerTeams[i];
                    if (!DAT_UnitsState.getAliveLordForPlayer(i)) {
                        entries[count].unknown4 = 0;
                        entries[count].unknown8 = 0;
                        ++count;
                        noLord[i] = 1;
                        continue;
                    }
                } else {
                    teams[count] = DAT_GameState.mapAndTime.playerTeams[i];
                }
                ++count;
            }
            // no initial value: the first pick sets it (`= 0` puts a xor where the original loads the slot)
            int lowestTeam;
            for (int k = 0; k < count; ++k) {
                int found = -1;
                for (int j = 0; j < count; ++j) {
                    if (entries[j].id && (found == -1 || teams[j] < lowestTeam)) {
                        lowestTeam = teams[j];
                        found = j;
                    }
                }
                if (found < 0) {
                    break;
                }
                // the sorted ids start at index 1, as the original's do
                sorted[k + 1] = entries[found].id;
                entries[found].id = 0;
            }
            // the previous team in its own variable, set before the positions (the sort's variable: the slots move)
            int prev = 1;
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            int iconY = rowY - 4;
            int markX = listX + 2;
            for (int n = 1; n < countof(DAT_GameSynchronyState.finalResults.active); ++n) {
                if (n > 1) {
                    rowY += 22;
                    iconY += 22;
                    avatarX += 80;
                    markX += 80;
                }
                int const id = sorted[n];
                if (id < 1) {
                    break;
                }
                // a new team starts a new group
                // teams are stored by count, read by id - 1 as in the original (the same while players 1 to id play)
                if (teams[id - 1] > prev) {
                    prev = teams[id - 1];
                    DAT_TextureRenderCoreObject.renderGM(
                        OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 576, avatarX, avatarY + 25);
                    avatarX += 36;
                    markX += 36;
                }
                if (noLord[id] && (int)DAT_GameCore.mapTimeInTicks > (int)(DAT_GameCore.section1127 + 200)) {
                    DAT_TextureRenderCoreObject.renderGM(OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 665, listX, iconY);
                }
                OpenSHC::UI::MenuViews::CrusadeMissionIntro::RenderPlayerAvatars(id, avatarX, avatarY);
                // the same test again after the avatar, as the original makes it
                if (noLord[id] && (int)DAT_GameCore.mapTimeInTicks > (int)(DAT_GameCore.section1127 + 200)) {
                    DAT_PencilRenderCore.dimBox(markX, avatarY + 2, avatarX + 69, avatarY + 69);
                    DAT_TextureRenderCoreObject.renderGM(
                        OpenSHC::DE::SHCDE::GM_INTERFACE_ICONS2, 665, markX, avatarY + 2);
                }
                DAT_TextManagerObject.renderInGameTextWithShadow(DAT_GameSynchronyState.DAT_PlayerNames[id], listX + 44,
                    rowY, OpenSHC::Text::TTA_LEFT,
                    DAT_RenderingDefinedData.ColorArray[DAT_BlendingDefinedData.PlayerSlotUnitColor[id]], 0, 18, FALSE,
                    0);
                // the blend strength the long way round, as the original computes it
                DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_INTERFACE_ICONS_2, id + 469,
                    listX + 20, iconY, (DAT_ButtonBackgroundBlendStrength - 32) * 32 / 32 + 32);
            }
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
        }

    }
}
}
