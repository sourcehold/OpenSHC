#include "../CrusadeMap.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Drawing.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuViews/Campaign.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/TrailType.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Rendering/Colors/BGR24.hpp"
#include "OpenSHC/Rendering/Colors/ColorsEnum.hpp"
#include "OpenSHC/Rendering/Enums/RenderTarget.hpp"
#include "OpenSHC/Rendering/ScreenResolutionEnum.hpp"
#include "OpenSHC/Text/GameLanguage.hpp"
#include "OpenSHC/Text/TextAlignment.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/BOOLEnum_00ed313c.hpp"
#include "OpenSHC/Globals/DAT_CurrentlyRenderedSpriteID.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_MissionDefinedData.hpp"
#include "OpenSHC/Globals/DAT_RenderedUnitOwner.hpp"
#include "OpenSHC/Globals/DAT_SFXState.hpp"
#include "OpenSHC/Globals/DAT_TextManagerObject.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/DWORD_00ed27a8.hpp"
#include "OpenSHC/Globals/DWORD_00ed311c.hpp"
#include "OpenSHC/Globals/DWORD_00ed3138.hpp"
#include "OpenSHC/Globals/INT_00eb9b48.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuViews {

        using OpenSHC::DE::SHCDE::eGM;
        using OpenSHC::DE::SHCDE::eTextSections;
        using OpenSHC::Game::TrailType;
        using OpenSHC::IO::Graphics::GmID;
        using OpenSHC::Rendering::ScreenResolutionEnum;
        using OpenSHC::Rendering::Colors::BGR24;
        using OpenSHC::Rendering::Enums::RenderTarget;
        using OpenSHC::Text::GameLanguage;
        using OpenSHC::Text::TextAlignment;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        // FUNCTION: STRONGHOLDCRUSADER 0x004DE300
        void CrusadeMap::MenuView_CrusadeMap_DoEveryFrame()
        {
            if (!(BOOLEnum_00ed313c & TRUE)) {
                BOOLEnum_00ed313c |= TRUE;
                DWORD_00ed3138 = timeGetTime();
            }
            DWORD const now = timeGetTime();
            if (DWORD_00ed311c != 0 && timeGetTime() - DWORD_00ed311c > 1000) {
                DWORD_00ed311c = 0;
                // "Afraid?"
                DAT_SFXState.playWAVSFX("ri_kick_player_01.wav");
            }
            int frame = (now - DWORD_00ed3138) / 50;
            if (frame > 15) {
                frame = 0;
                DWORD_00ed3138 = timeGetTime();
            }
            // left uninitialised by the original when INT_00eb9b48 is negative
            int lordFrame;
            if (INT_00eb9b48 == 0) {
                int index = (now - DWORD_00ed27a8) / 100;
                if (index > 21) {
                    index = 0;
                    DWORD_00ed27a8 = timeGetTime();
                }
                lordFrame = DAT_MissionDefinedData.crusadeMapLordAnimationFrames[index];
            }
            if (INT_00eb9b48 > 0) {
                lordFrame = (now - DWORD_00ed27a8) / 40;
                if (lordFrame > 44) {
                    INT_00eb9b48 = 0;
                    DWORD_00ed27a8 = timeGetTime();
                    lordFrame = 36;
                } else if (lordFrame > 36) {
                    lordFrame = 36;
                }
            }
            OpenSHC::UI::MenuViews::Campaign::RenderLoadedGfxInMenuArea(0, 0, 0);
            DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            int const left = DAT_WindowAndDirectDraw.mainMenuBorderWidth
                - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[204].originX - 11;
            int const top = DAT_WindowAndDirectDraw.mainMenuBorderHeight
                - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[204].originY + 18;
            // first edition only: icons move 4 frames on from mission 19 and again from 35, unless that one was skipped
            int iconShift = 0;
            // one loop counter serves all three trails, as in the original's register use
            int i;
            if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_FIRST_EDITION) {
                for (i = 0; i < DAT_GameCore.furthestSkirmishTrailMission; ++i) {
                    if (i >= 49) {
                        break;
                    }
                    if (i == DAT_GameCore.skirmishTrailProgress) {
                        // the lord at mission 35 does not fit at 800x600: he stands 30 pixels further left
                        if (i == 34
                            && DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                            DAT_TextureRenderCoreObject.renderGMWithBlending(
                                OpenSHC::IO::Graphics::GID_SKIRMISH_TRAIL_ICONS, lordFrame + 94,
                                DAT_MissionDefinedData.SkirmishTrailMissionPositions[i][0] - 20 + left,
                                DAT_MissionDefinedData.SkirmishTrailMissionPositions[i][1] - 26 + top, 16);
                        } else {
                            DAT_TextureRenderCoreObject.renderGMWithBlending(
                                OpenSHC::IO::Graphics::GID_SKIRMISH_TRAIL_ICONS, lordFrame + 94,
                                DAT_MissionDefinedData.SkirmishTrailMissionPositions[i][0] + 10 + left,
                                DAT_MissionDefinedData.SkirmishTrailMissionPositions[i][1] - 26 + top, 16);
                        }
                    }
                    if (DAT_GameCore.skirmishTrailMonthsTakenOrChicken[i] != -1200) {
                        if (i == 0x12 || i == 0x22) {
                            iconShift += 4;
                        }
                        DAT_TextureRenderCoreObject.renderGMWithBlending(
                            OpenSHC::IO::Graphics::GID_SKIRMISH_TRAIL_ICONS,
                            DAT_MissionDefinedData.SkirmishTrailIconOffsets[i] + 45 + iconShift,
                            DAT_MissionDefinedData.SkirmishTrailMissionPositions[i][0] + left,
                            DAT_MissionDefinedData.SkirmishTrailMissionPositions[i][1] + top, 16);
                    }
                    if (i == DAT_GameCore.skirmishTrailProgress) {
                        // the lord at mission 35 does not fit at 800x600: he stands 30 pixels further left
                        if (i == 34
                            && DAT_WindowAndDirectDraw.currentGameResolution == OpenSHC::Rendering::SRE_800x600) {
                            DAT_TextureRenderCoreObject.renderGM((OpenSHC::DE::SHCDE::eGM)204, lordFrame + 57,
                                DAT_MissionDefinedData.SkirmishTrailMissionPositions[i][0] - 20 + left,
                                DAT_MissionDefinedData.SkirmishTrailMissionPositions[i][1] - 26 + top);
                        } else {
                            DAT_TextureRenderCoreObject.renderGM((OpenSHC::DE::SHCDE::eGM)204, lordFrame + 57,
                                DAT_MissionDefinedData.SkirmishTrailMissionPositions[i][0] + 10 + left,
                                DAT_MissionDefinedData.SkirmishTrailMissionPositions[i][1] - 26 + top);
                        }
                    }
                    if (DAT_GameCore.skirmishTrailMonthsTakenOrChicken[i] != -1200) {
                        DAT_TextureRenderCoreObject.renderGM((OpenSHC::DE::SHCDE::eGM)204,
                            DAT_MissionDefinedData.SkirmishTrailIconOffsets[i] + 33 + iconShift,
                            DAT_MissionDefinedData.SkirmishTrailMissionPositions[i][0] + left,
                            DAT_MissionDefinedData.SkirmishTrailMissionPositions[i][1] + top);
                    } else {
                        DAT_RenderedUnitOwner = 0;
                        DAT_CurrentlyRenderedSpriteID = DAT_MissionDefinedData.SkirmishTrailMissionRenderData[i][0];
                        DAT_TextureRenderCoreObject.renderGM(
                            (OpenSHC::DE::SHCDE::eGM)DAT_MissionDefinedData.SkirmishTrailMissionRenderData[i][0],
                            DAT_MissionDefinedData.SkirmishTrailMissionRenderData[i][1],
                            DAT_MissionDefinedData.SkirmishTrailMissionRenderData[i][2]
                                + DAT_MissionDefinedData.SkirmishTrailMissionPositions[i][0] + left,
                            DAT_MissionDefinedData.SkirmishTrailMissionRenderData[i][3]
                                + DAT_MissionDefinedData.SkirmishTrailMissionPositions[i][1] + top);
                    }
                }
                int const progress = DAT_GameCore.skirmishTrailProgress;
                if (progress == DAT_GameCore.furthestSkirmishTrailMission || progress == 0x31) {
                    DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_SKIRMISH_TRAIL_ICONS,
                        lordFrame + 94, DAT_MissionDefinedData.SkirmishTrailMissionPositions[progress][0] + 10 + left,
                        DAT_MissionDefinedData.SkirmishTrailMissionPositions[progress][1] - 26 + top, 16);
                    DAT_TextureRenderCoreObject.renderGM((OpenSHC::DE::SHCDE::eGM)204, lordFrame + 57,
                        DAT_MissionDefinedData.SkirmishTrailMissionPositions[progress][0] + 10 + left,
                        DAT_MissionDefinedData.SkirmishTrailMissionPositions[progress][1] - 26 + top);
                }
                // animated marker on the furthest mission reached
                int next = DAT_GameCore.furthestSkirmishTrailMission;
                if (next > 49) {
                    next = 49;
                }
                int const mapX = DAT_WindowAndDirectDraw.mainMenuBorderWidth
                    - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[204].originX;
                int const mapY = DAT_WindowAndDirectDraw.mainMenuBorderHeight
                    - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[204].originY;
                if (next != DAT_GameCore.skirmishTrailProgress) {
                    DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_SKIRMISH_TRAIL_ICONS,
                        frame + 17, DAT_MissionDefinedData.SkirmishTrailMissionPositions[next][0] + mapX,
                        DAT_MissionDefinedData.SkirmishTrailMissionPositions[next][1] + mapY, 16);
                }
                DAT_TextureRenderCoreObject.renderGM((OpenSHC::DE::SHCDE::eGM)204, frame + 1,
                    DAT_MissionDefinedData.SkirmishTrailMissionPositions[next][0] + mapX,
                    DAT_MissionDefinedData.SkirmishTrailMissionPositions[next][1] + mapY);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                // "<number>. <mission name>"
                DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_GameCore.skirmishTrailProgress + 1,
                    DAT_WindowAndDirectDraw.mainMenuBorderWidth + 10, DAT_WindowAndDirectDraw.mainMenuBorderHeight + 16,
                    OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_CCFAFF, 16, FALSE, 0);
                DAT_TextManagerObject.renderTextToScreen(".", DAT_WindowAndDirectDraw.mainMenuBorderWidth + 11,
                    DAT_WindowAndDirectDraw.mainMenuBorderHeight + 16, OpenSHC::Text::TTA_LEFT,
                    Rendering::Colors::COL_CCFAFF, 16, TRUE, 0);
                int const nameY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 16;
                int const nameX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 16;
                int const trail = DAT_GameCore.skirmishTrailProgress + 1;
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_TRAIL_NAMES_CRU, trail),
                    nameX, nameY, OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_CCFAFF, 16, TRUE, 0);
#ifdef OPENSHC_CJK
                // the year the mission starts in, behind the era
                DAT_TextManagerObject.renderTextToScreen(S_A_D__005AB5E4,
                    DAT_WindowAndDirectDraw.mainMenuBorderWidth + 16, DAT_WindowAndDirectDraw.mainMenuBorderHeight + 48,
                    OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                DAT_TextManagerObject.renderNumberToScreenWithBlend(
                    DAT_GameCore.skirmishTrailStartDateInMonths[DAT_GameCore.skirmishTrailProgress] / 12,
                    DAT_WindowAndDirectDraw.mainMenuBorderWidth + 17, DAT_WindowAndDirectDraw.mainMenuBorderHeight + 48,
                    OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_CCFAFF, 18, TRUE, 0);
                // the date reached so far: era, year, month
                DAT_TextManagerObject.renderTextToScreen(S_A_D__005AB5E4,
                    DAT_WindowAndDirectDraw.mainMenuBorderWidth + 600,
                    DAT_WindowAndDirectDraw.mainMenuBorderHeight + 21, OpenSHC::Text::TTA_LEFT,
                    Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                DAT_TextManagerObject.renderNumberToScreenWithBlend((int)DAT_GameCore.skirmishTrailYearReached / 12,
                    DAT_WindowAndDirectDraw.mainMenuBorderWidth + 606,
                    DAT_WindowAndDirectDraw.mainMenuBorderHeight + 16, OpenSHC::Text::TTA_LEFT,
                    Rendering::Colors::COL_CCFAFF, 17, TRUE, 0);
                int const monthY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 16;
                int const monthX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 612;
                int const month = (int)DAT_GameCore.skirmishTrailYearReached % 12;
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MONTHS, month), monthX,
                    monthY, OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_CCFAFF, 17, TRUE, 0);
#else
                // the year the mission starts in
                DAT_TextManagerObject.renderNumberToScreenWithBlend(
                    DAT_GameCore.skirmishTrailStartDateInMonths[DAT_GameCore.skirmishTrailProgress] / 12,
                    DAT_WindowAndDirectDraw.mainMenuBorderWidth + 16, DAT_WindowAndDirectDraw.mainMenuBorderHeight + 48,
                    OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                if (DAT_TextManagerObject.gameLanguage != OpenSHC::Text::GL_GERMAN) {
                    DAT_TextManagerObject.renderTextToScreen(S_A_D__005AB5E4,
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 17,
                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + 48, OpenSHC::Text::TTA_LEFT,
                        Rendering::Colors::COL_CCFAFF, 18, TRUE, 0);
                } else {
                    DAT_TextManagerObject.renderTextToScreen(" n. Chr.",
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 17,
                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + 48, OpenSHC::Text::TTA_LEFT,
                        Rendering::Colors::COL_CCFAFF, 18, TRUE, 0);
                }
                // the date reached so far
                DAT_TextManagerObject.renderNumberToScreenWithBlend((int)DAT_GameCore.skirmishTrailYearReached / 12,
                    DAT_WindowAndDirectDraw.mainMenuBorderWidth + 695,
                    DAT_WindowAndDirectDraw.mainMenuBorderHeight + 16, OpenSHC::Text::TTA_LEFT,
                    Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
                int const monthY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 16;
                int const monthX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 690;
                int const month = (int)DAT_GameCore.skirmishTrailYearReached % 12;
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MONTHS, month), monthX,
                    monthY, OpenSHC::Text::TTA_RIGHT, Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
                if (DAT_TextManagerObject.gameLanguage != OpenSHC::Text::GL_GERMAN) {
                    DAT_TextManagerObject.renderTextToScreen(S_A_D__005AB5E4,
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 700,
                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + 21, OpenSHC::Text::TTA_LEFT,
                        Rendering::Colors::COL_CCFAFF, 18, TRUE, 0);
                } else {
                    DAT_TextManagerObject.renderTextToScreen(" n. Chr.",
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 700,
                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + 21, OpenSHC::Text::TTA_LEFT,
                        Rendering::Colors::COL_CCFAFF, 18, TRUE, 0);
                }
#endif
                if (DAT_GameCore.furthestSkirmishTrailMission == 50) {
                    // "Crusader Trail Completed!"
                    int const doneY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 574;
                    int const doneX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 220;
                    DAT_TextManagerObject.renderTextToScreen(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE, 6),
                        doneX, doneY, OpenSHC::Text::TTA_CENTER, Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                }
            } else if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_WARCHEST) {
                for (i = 0; i < DAT_GameCore.furthestWarchestTrailMission; ++i) {
                    if (i >= 29) {
                        break;
                    }
                    if (i == DAT_GameCore.warchestTrailProgress) {
                        DAT_TextureRenderCoreObject.renderGMWithBlending(
                            OpenSHC::IO::Graphics::GID_SKIRMISH_TRAIL_ICONS, lordFrame + 94,
                            DAT_MissionDefinedData.WarchestTrailMissionPositions[i][0] + 10 + left,
                            DAT_MissionDefinedData.WarchestTrailMissionPositions[i][1] - 26 + top, 16);
                    }
                    if (DAT_GameCore.warchestTrailMonthsTakenOrChicken[i] != -1200) {
                        DAT_TextureRenderCoreObject.renderGMWithBlending(
                            OpenSHC::IO::Graphics::GID_SKIRMISH_TRAIL_ICONS,
                            DAT_MissionDefinedData.SkirmishTrailIconOffsets[i] + 45,
                            DAT_MissionDefinedData.WarchestTrailMissionPositions[i][0] + left,
                            DAT_MissionDefinedData.WarchestTrailMissionPositions[i][1] + top, 16);
                    }
                    if (i == DAT_GameCore.warchestTrailProgress) {
                        DAT_TextureRenderCoreObject.renderGM((OpenSHC::DE::SHCDE::eGM)204, lordFrame + 57,
                            DAT_MissionDefinedData.WarchestTrailMissionPositions[i][0] + 10 + left,
                            DAT_MissionDefinedData.WarchestTrailMissionPositions[i][1] - 26 + top);
                    }
                    if (DAT_GameCore.warchestTrailMonthsTakenOrChicken[i] != -1200) {
                        DAT_TextureRenderCoreObject.renderGM((OpenSHC::DE::SHCDE::eGM)204,
                            DAT_MissionDefinedData.SkirmishTrailIconOffsets[i] + 33,
                            DAT_MissionDefinedData.WarchestTrailMissionPositions[i][0] + left,
                            DAT_MissionDefinedData.WarchestTrailMissionPositions[i][1] + top);
                    } else {
                        DAT_RenderedUnitOwner = 0;
                        DAT_CurrentlyRenderedSpriteID = DAT_MissionDefinedData.SkirmishTrailMissionRenderData[i][0];
                        DAT_TextureRenderCoreObject.renderGM(
                            (OpenSHC::DE::SHCDE::eGM)DAT_MissionDefinedData.SkirmishTrailMissionRenderData[i][0],
                            DAT_MissionDefinedData.SkirmishTrailMissionRenderData[i][1],
                            DAT_MissionDefinedData.WarchestTrailMissionPositions[i][0]
                                + DAT_MissionDefinedData.SkirmishTrailMissionRenderData[i][2] + left,
                            DAT_MissionDefinedData.WarchestTrailMissionPositions[i][1]
                                + DAT_MissionDefinedData.SkirmishTrailMissionRenderData[i][3] + top);
                    }
                }
                int const progress = DAT_GameCore.warchestTrailProgress;
                if (progress == DAT_GameCore.furthestWarchestTrailMission || progress == 0x1d) {
                    DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_SKIRMISH_TRAIL_ICONS,
                        lordFrame + 94, DAT_MissionDefinedData.WarchestTrailMissionPositions[progress][0] + 10 + left,
                        DAT_MissionDefinedData.WarchestTrailMissionPositions[progress][1] - 26 + top, 16);
                    DAT_TextureRenderCoreObject.renderGM((OpenSHC::DE::SHCDE::eGM)204, lordFrame + 57,
                        DAT_MissionDefinedData.WarchestTrailMissionPositions[progress][0] + 10 + left,
                        DAT_MissionDefinedData.WarchestTrailMissionPositions[progress][1] - 26 + top);
                }
                // animated marker on the furthest mission reached
                int next = DAT_GameCore.furthestWarchestTrailMission;
                if (next > 29) {
                    next = 29;
                }
                int const mapX = DAT_WindowAndDirectDraw.mainMenuBorderWidth
                    - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[204].originX;
                int const mapY = DAT_WindowAndDirectDraw.mainMenuBorderHeight
                    - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[204].originY;
                if (next != DAT_GameCore.warchestTrailProgress) {
                    DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_SKIRMISH_TRAIL_ICONS,
                        frame + 17, DAT_MissionDefinedData.WarchestTrailMissionPositions[next][0] + mapX,
                        DAT_MissionDefinedData.WarchestTrailMissionPositions[next][1] + mapY, 16);
                }
                DAT_TextureRenderCoreObject.renderGM((OpenSHC::DE::SHCDE::eGM)204, frame + 1,
                    DAT_MissionDefinedData.WarchestTrailMissionPositions[next][0] + mapX,
                    DAT_MissionDefinedData.WarchestTrailMissionPositions[next][1] + mapY);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                // "<number>. <mission name>"
                DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_GameCore.warchestTrailProgress + 51,
                    DAT_WindowAndDirectDraw.mainMenuBorderWidth + 10, DAT_WindowAndDirectDraw.mainMenuBorderHeight + 16,
                    OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_CCFAFF, 16, FALSE, 0);
                DAT_TextManagerObject.renderTextToScreen(".", DAT_WindowAndDirectDraw.mainMenuBorderWidth + 11,
                    DAT_WindowAndDirectDraw.mainMenuBorderHeight + 16, OpenSHC::Text::TTA_LEFT,
                    Rendering::Colors::COL_CCFAFF, 16, TRUE, 0);
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(
                        OpenSHC::DE::SHCDE::TEXT_TRAIL_NAMES_CRU, DAT_GameCore.warchestTrailProgress + 51),
                    DAT_WindowAndDirectDraw.mainMenuBorderWidth + 16, DAT_WindowAndDirectDraw.mainMenuBorderHeight + 16,
                    OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_CCFAFF, 16, TRUE, 0);
#ifdef OPENSHC_CJK
                // the year the mission starts in, behind the era (the original takes the skirmish trail's mission here)
                DAT_TextManagerObject.renderTextToScreen(S_A_D__005AB5E4,
                    DAT_WindowAndDirectDraw.mainMenuBorderWidth + 16, DAT_WindowAndDirectDraw.mainMenuBorderHeight + 48,
                    OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                DAT_TextManagerObject.renderNumberToScreenWithBlend(
                    DAT_GameCore.warchestTrailStartDatesInMonths[DAT_GameCore.skirmishTrailProgress] / 12,
                    DAT_WindowAndDirectDraw.mainMenuBorderWidth + 17, DAT_WindowAndDirectDraw.mainMenuBorderHeight + 48,
                    OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_CCFAFF, 18, TRUE, 0);
                // the date reached so far: era, year, month
                DAT_TextManagerObject.renderTextToScreen(S_A_D__005AB5E4,
                    DAT_WindowAndDirectDraw.mainMenuBorderWidth + 600,
                    DAT_WindowAndDirectDraw.mainMenuBorderHeight + 21, OpenSHC::Text::TTA_LEFT,
                    Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                DAT_TextManagerObject.renderNumberToScreenWithBlend((int)DAT_GameCore.warchestTrailYearReached / 12,
                    DAT_WindowAndDirectDraw.mainMenuBorderWidth + 606,
                    DAT_WindowAndDirectDraw.mainMenuBorderHeight + 16, OpenSHC::Text::TTA_LEFT,
                    Rendering::Colors::COL_CCFAFF, 17, TRUE, 0);
                int const monthY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 16;
                int const monthX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 612;
                int const month = (int)DAT_GameCore.warchestTrailYearReached % 12;
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MONTHS, month), monthX,
                    monthY, OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_CCFAFF, 17, TRUE, 0);
#else
                // the year the mission starts in
                DAT_TextManagerObject.renderNumberToScreenWithBlend(
                    DAT_GameCore.warchestTrailStartDatesInMonths[DAT_GameCore.warchestTrailProgress] / 12,
                    DAT_WindowAndDirectDraw.mainMenuBorderWidth + 16, DAT_WindowAndDirectDraw.mainMenuBorderHeight + 48,
                    OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                if (DAT_TextManagerObject.gameLanguage != OpenSHC::Text::GL_GERMAN) {
                    DAT_TextManagerObject.renderTextToScreen(S_A_D__005AB5E4,
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 17,
                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + 48, OpenSHC::Text::TTA_LEFT,
                        Rendering::Colors::COL_CCFAFF, 18, TRUE, 0);
                } else {
                    DAT_TextManagerObject.renderTextToScreen(" n. Chr.",
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 17,
                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + 48, OpenSHC::Text::TTA_LEFT,
                        Rendering::Colors::COL_CCFAFF, 18, TRUE, 0);
                }
                // the date reached so far
                DAT_TextManagerObject.renderNumberToScreenWithBlend((int)DAT_GameCore.warchestTrailYearReached / 12,
                    DAT_WindowAndDirectDraw.mainMenuBorderWidth + 695,
                    DAT_WindowAndDirectDraw.mainMenuBorderHeight + 16, OpenSHC::Text::TTA_LEFT,
                    Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
                int const monthY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 16;
                int const monthX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 690;
                int const month = (int)DAT_GameCore.warchestTrailYearReached % 12;
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MONTHS, month), monthX,
                    monthY, OpenSHC::Text::TTA_RIGHT, Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
                if (DAT_TextManagerObject.gameLanguage != OpenSHC::Text::GL_GERMAN) {
                    DAT_TextManagerObject.renderTextToScreen(S_A_D__005AB5E4,
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 700,
                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + 21, OpenSHC::Text::TTA_LEFT,
                        Rendering::Colors::COL_CCFAFF, 18, TRUE, 0);
                } else {
                    DAT_TextManagerObject.renderTextToScreen(" n. Chr.",
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 700,
                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + 21, OpenSHC::Text::TTA_LEFT,
                        Rendering::Colors::COL_CCFAFF, 18, TRUE, 0);
                }
#endif
                if (DAT_GameCore.furthestWarchestTrailMission == 30) {
                    // "Crusader Trail Completed!"
                    int const doneY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 574;
                    int const doneX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 220;
                    DAT_TextManagerObject.renderTextToScreen(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE, 6),
                        doneX, doneY, OpenSHC::Text::TTA_CENTER, Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                }
            } else if (DAT_GameCore.currentTrailType == OpenSHC::Game::TT_EXTREME) {
                for (i = 0; i < DAT_GameCore.furthestExtremeTrailMission; ++i) {
                    if (i >= 19) {
                        break;
                    }
                    if (i == DAT_GameCore.extremeTrailProgress) {
                        DAT_TextureRenderCoreObject.renderGMWithBlending(
                            OpenSHC::IO::Graphics::GID_SKIRMISH_TRAIL_ICONS, lordFrame + 94,
                            DAT_MissionDefinedData.ExtremeTrailMissionPositions[i][0] + 10 + left,
                            DAT_MissionDefinedData.ExtremeTrailMissionPositions[i][1] - 26 + top, 16);
                    }
                    if (DAT_GameCore.extremeTrailMonthsTakenOrChicken[i] != -1200) {
                        DAT_TextureRenderCoreObject.renderGMWithBlending(
                            OpenSHC::IO::Graphics::GID_SKIRMISH_TRAIL_ICONS,
                            DAT_MissionDefinedData.SkirmishTrailIconOffsets[i] + 45,
                            DAT_MissionDefinedData.ExtremeTrailMissionPositions[i][0] + left,
                            DAT_MissionDefinedData.ExtremeTrailMissionPositions[i][1] + top, 16);
                    }
                    if (i == DAT_GameCore.extremeTrailProgress) {
                        DAT_TextureRenderCoreObject.renderGM((OpenSHC::DE::SHCDE::eGM)204, lordFrame + 57,
                            DAT_MissionDefinedData.ExtremeTrailMissionPositions[i][0] + 10 + left,
                            DAT_MissionDefinedData.ExtremeTrailMissionPositions[i][1] - 26 + top);
                    }
                    if (DAT_GameCore.extremeTrailMonthsTakenOrChicken[i] != -1200) {
                        DAT_TextureRenderCoreObject.renderGM((OpenSHC::DE::SHCDE::eGM)204,
                            DAT_MissionDefinedData.SkirmishTrailIconOffsets[i] + 33,
                            DAT_MissionDefinedData.ExtremeTrailMissionPositions[i][0] + left,
                            DAT_MissionDefinedData.ExtremeTrailMissionPositions[i][1] + top);
                    } else {
                        DAT_RenderedUnitOwner = 0;
                        DAT_CurrentlyRenderedSpriteID = DAT_MissionDefinedData.SkirmishTrailMissionRenderData[i][0];
                        DAT_TextureRenderCoreObject.renderGM(
                            (OpenSHC::DE::SHCDE::eGM)DAT_MissionDefinedData.SkirmishTrailMissionRenderData[i][0],
                            DAT_MissionDefinedData.SkirmishTrailMissionRenderData[i][1],
                            DAT_MissionDefinedData.ExtremeTrailMissionPositions[i][0] + left
                                + DAT_MissionDefinedData.SkirmishTrailMissionRenderData[i][2],
                            DAT_MissionDefinedData.ExtremeTrailMissionPositions[i][1]
                                + DAT_MissionDefinedData.SkirmishTrailMissionRenderData[i][3] + top);
                    }
                }
                int const progress = DAT_GameCore.extremeTrailProgress;
                if (progress == DAT_GameCore.furthestExtremeTrailMission || progress == 0x13) {
                    DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_SKIRMISH_TRAIL_ICONS,
                        lordFrame + 94, DAT_MissionDefinedData.ExtremeTrailMissionPositions[progress][0] + 10 + left,
                        DAT_MissionDefinedData.ExtremeTrailMissionPositions[progress][1] - 26 + top, 16);
                    DAT_TextureRenderCoreObject.renderGM((OpenSHC::DE::SHCDE::eGM)204, lordFrame + 57,
                        DAT_MissionDefinedData.ExtremeTrailMissionPositions[progress][0] + 10 + left,
                        DAT_MissionDefinedData.ExtremeTrailMissionPositions[progress][1] - 26 + top);
                }
                // animated marker on the furthest mission reached
                int next = DAT_GameCore.furthestExtremeTrailMission;
                if (next > 19) {
                    next = 19;
                }
                int const mapX = DAT_WindowAndDirectDraw.mainMenuBorderWidth
                    - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[204].originX;
                int const mapY = DAT_WindowAndDirectDraw.mainMenuBorderHeight
                    - DAT_TextureRenderCoreObject.gmFileHeaderColorpaletteArray[204].originY;
                if (next != DAT_GameCore.extremeTrailProgress) {
                    DAT_TextureRenderCoreObject.renderGMWithBlending(OpenSHC::IO::Graphics::GID_SKIRMISH_TRAIL_ICONS,
                        frame + 17, DAT_MissionDefinedData.ExtremeTrailMissionPositions[next][0] + mapX,
                        DAT_MissionDefinedData.ExtremeTrailMissionPositions[next][1] + mapY, 16);
                }
                DAT_TextureRenderCoreObject.renderGM((OpenSHC::DE::SHCDE::eGM)204, frame + 1,
                    DAT_MissionDefinedData.ExtremeTrailMissionPositions[next][0] + mapX,
                    DAT_MissionDefinedData.ExtremeTrailMissionPositions[next][1] + mapY);
                DAT_TextureRenderCoreObject.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                // "<number>. <mission name>"
                DAT_TextManagerObject.renderNumberToScreenWithBlend(DAT_GameCore.extremeTrailProgress + 1,
                    DAT_WindowAndDirectDraw.mainMenuBorderWidth + 10, DAT_WindowAndDirectDraw.mainMenuBorderHeight + 16,
                    OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_CCFAFF, 16, FALSE, 0);
                DAT_TextManagerObject.renderTextToScreen(".", DAT_WindowAndDirectDraw.mainMenuBorderWidth + 11,
                    DAT_WindowAndDirectDraw.mainMenuBorderHeight + 16, OpenSHC::Text::TTA_LEFT,
                    Rendering::Colors::COL_CCFAFF, 16, TRUE, 0);
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(
                        OpenSHC::DE::SHCDE::TEXT_TRAIL_NAMES_CRU, DAT_GameCore.extremeTrailProgress + 81),
                    DAT_WindowAndDirectDraw.mainMenuBorderWidth + 16, DAT_WindowAndDirectDraw.mainMenuBorderHeight + 16,
                    OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_CCFAFF, 16, TRUE, 0);
#ifdef OPENSHC_CJK
                // the year the mission starts in, behind the era (the original takes the skirmish trail's mission here)
                DAT_TextManagerObject.renderTextToScreen(S_A_D__005AB5E4,
                    DAT_WindowAndDirectDraw.mainMenuBorderWidth + 16, DAT_WindowAndDirectDraw.mainMenuBorderHeight + 48,
                    OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                DAT_TextManagerObject.renderNumberToScreenWithBlend(
                    DAT_GameCore.extremeTrailStartDatesInMonths[DAT_GameCore.skirmishTrailProgress] / 12,
                    DAT_WindowAndDirectDraw.mainMenuBorderWidth + 17, DAT_WindowAndDirectDraw.mainMenuBorderHeight + 48,
                    OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_CCFAFF, 18, TRUE, 0);
                // the date reached so far: era, year, month
                DAT_TextManagerObject.renderTextToScreen(S_A_D__005AB5E4,
                    DAT_WindowAndDirectDraw.mainMenuBorderWidth + 600,
                    DAT_WindowAndDirectDraw.mainMenuBorderHeight + 21, OpenSHC::Text::TTA_LEFT,
                    Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                DAT_TextManagerObject.renderNumberToScreenWithBlend((int)DAT_GameCore.extremeTrailYearReached / 12,
                    DAT_WindowAndDirectDraw.mainMenuBorderWidth + 606,
                    DAT_WindowAndDirectDraw.mainMenuBorderHeight + 16, OpenSHC::Text::TTA_LEFT,
                    Rendering::Colors::COL_CCFAFF, 17, TRUE, 0);
                int const monthY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 16;
                int const monthX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 612;
                int const month = (int)DAT_GameCore.extremeTrailYearReached % 12;
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MONTHS, month), monthX,
                    monthY, OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_CCFAFF, 17, TRUE, 0);
#else
                // the year the mission starts in
                DAT_TextManagerObject.renderNumberToScreenWithBlend(
                    DAT_GameCore.extremeTrailStartDatesInMonths[DAT_GameCore.extremeTrailProgress] / 12,
                    DAT_WindowAndDirectDraw.mainMenuBorderWidth + 16, DAT_WindowAndDirectDraw.mainMenuBorderHeight + 48,
                    OpenSHC::Text::TTA_LEFT, Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                if (DAT_TextManagerObject.gameLanguage != OpenSHC::Text::GL_GERMAN) {
                    DAT_TextManagerObject.renderTextToScreen(S_A_D__005AB5E4,
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 17,
                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + 48, OpenSHC::Text::TTA_LEFT,
                        Rendering::Colors::COL_CCFAFF, 18, TRUE, 0);
                } else {
                    DAT_TextManagerObject.renderTextToScreen(" n. Chr.",
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 17,
                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + 48, OpenSHC::Text::TTA_LEFT,
                        Rendering::Colors::COL_CCFAFF, 18, TRUE, 0);
                }
                // the date reached so far
                DAT_TextManagerObject.renderNumberToScreenWithBlend((int)DAT_GameCore.extremeTrailYearReached / 12,
                    DAT_WindowAndDirectDraw.mainMenuBorderWidth + 695,
                    DAT_WindowAndDirectDraw.mainMenuBorderHeight + 16, OpenSHC::Text::TTA_LEFT,
                    Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
                int const monthY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 16;
                int const monthX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 690;
                int const month = (int)DAT_GameCore.extremeTrailYearReached % 12;
                DAT_TextManagerObject.renderTextToScreen(
                    DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_MONTHS, month), monthX,
                    monthY, OpenSHC::Text::TTA_RIGHT, Rendering::Colors::COL_CCFAFF, 17, FALSE, 0);
                if (DAT_TextManagerObject.gameLanguage != OpenSHC::Text::GL_GERMAN) {
                    DAT_TextManagerObject.renderTextToScreen(S_A_D__005AB5E4,
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 700,
                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + 21, OpenSHC::Text::TTA_LEFT,
                        Rendering::Colors::COL_CCFAFF, 18, TRUE, 0);
                } else {
                    DAT_TextManagerObject.renderTextToScreen(" n. Chr.",
                        DAT_WindowAndDirectDraw.mainMenuBorderWidth + 700,
                        DAT_WindowAndDirectDraw.mainMenuBorderHeight + 21, OpenSHC::Text::TTA_LEFT,
                        Rendering::Colors::COL_CCFAFF, 18, TRUE, 0);
                }
#endif
                if (DAT_GameCore.furthestExtremeTrailMission == 30) {
                    // "Crusader Trail Completed!"
                    int const doneY = DAT_WindowAndDirectDraw.mainMenuBorderHeight + 574;
                    int const doneX = DAT_WindowAndDirectDraw.mainMenuBorderWidth + 220;
                    DAT_TextManagerObject.renderTextToScreen(
                        DAT_TextManagerObject.getTextStringInGroupAtOffset(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE, 6),
                        doneX, doneY, OpenSHC::Text::TTA_CENTER, Rendering::Colors::COL_CCFAFF, 18, FALSE, 0);
                }
            }
        }
    }
}
}
