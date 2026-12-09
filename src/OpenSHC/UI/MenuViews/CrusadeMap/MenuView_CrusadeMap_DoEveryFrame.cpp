#include "../CrusadeMap.func.hpp"

#include "OpenSHC/Audio/SFX/SFXState.func.hpp"
#include "OpenSHC/Text/TextManager.func.hpp"
#include "OpenSHC/UI/Rendering.func.hpp"
#include "OpenSHC/UI/Rendering/TextureRenderCore.func.hpp"
#include "OpenSHC/DE/SHCDE/eGM.hpp"
#include "OpenSHC/DE/SHCDE/eTextSections.hpp"
#include "OpenSHC/Game/TrailType.hpp"
#include "OpenSHC/IO/Graphics/GmID.hpp"
#include "OpenSHC/Rendering/Colors/BGR24.hpp"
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
            if (!(BOOLEnum_00ed313c::instance & TRUE)) {
                BOOLEnum_00ed313c::instance = BOOLEnum_00ed313c::instance | TRUE;
                DWORD_00ed3138::instance = timeGetTime();
            }
            DWORD const now = timeGetTime();
            if (DWORD_00ed311c::instance != 0 && timeGetTime() - DWORD_00ed311c::instance > 1000) {
                DWORD_00ed311c::instance = 0;
                // "Afraid?"
                MACRO_CALL_MEMBER(OpenSHC::Audio::SFX::SFXState_Func::playWAVSFX, DAT_SFXState::ptr)(
                    "ri_kick_player_01.wav");
            }
            int frame = (now - DWORD_00ed3138::instance) / 50;
            if (frame > 15) {
                frame = 0;
                DWORD_00ed3138::instance = timeGetTime();
            }
            // left uninitialised by the original when INT_00eb9b48 is negative
            int lordFrame;
            if (INT_00eb9b48::instance == 0) {
                int index = (now - DWORD_00ed27a8::instance) / 100;
                if (index > 21) {
                    index = 0;
                    DWORD_00ed27a8::instance = timeGetTime();
                }
                lordFrame = DAT_MissionDefinedData::instance.field37_0x1314[index];
            }
            if (INT_00eb9b48::instance > 0) {
                lordFrame = (now - DWORD_00ed27a8::instance) / 40;
                if (lordFrame > 0x2c) {
                    INT_00eb9b48::instance = 0;
                    DWORD_00ed27a8::instance = timeGetTime();
                    lordFrame = 0x24;
                } else if (lordFrame > 0x24) {
                    lordFrame = 0x24;
                }
            }
            MACRO_CALL(OpenSHC::UI::Rendering_Func::RenderGfxHelperUnk)(0, 0, 0);
            DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_SCREEN_MENU;
            int const left = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth
                - DAT_TextureRenderCoreObject::instance.gmFileHeaderColorpaletteArray[0xcc].originX - 0xb;
            int const top = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight
                - DAT_TextureRenderCoreObject::instance.gmFileHeaderColorpaletteArray[0xcc].originY + 0x12;
            // mission icons move 4 frames on from mission 19 and again from mission 35
            int iconShift = 0;
            if (DAT_GameCore::instance.currentTrailType == OpenSHC::Game::TT_FIRST_EDITION) {
                for (int i = 0; i < DAT_GameCore::instance.furthestSkirmishTrailMission; i++) {
                    if (i >= 0x31) {
                        break;
                    }
                    if (i == DAT_GameCore::instance.skirmishTrailProgress) {
                        // the label of mission 35 does not fit at 800x600
                        if (i == 0x22
                            && DAT_WindowAndDirectDraw::instance.currentGameResolution
                                == OpenSHC::Rendering::SRE_800x600) {
                            MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending,
                                DAT_TextureRenderCoreObject::ptr)(OpenSHC::IO::Graphics::GID_SKIRMISH_TRAIL_ICONS,
                                lordFrame + 0x5e,
                                DAT_MissionDefinedData::instance.SkirmishTrailMissionPositions[0x22][0] - 0x14 + left,
                                DAT_MissionDefinedData::instance.SkirmishTrailMissionPositions[0x22][1] - 0x1a + top,
                                0x10);
                        } else {
                            MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending,
                                DAT_TextureRenderCoreObject::ptr)(OpenSHC::IO::Graphics::GID_SKIRMISH_TRAIL_ICONS,
                                lordFrame + 0x5e,
                                DAT_MissionDefinedData::instance.SkirmishTrailMissionPositions[i][0] + 10 + left,
                                DAT_MissionDefinedData::instance.SkirmishTrailMissionPositions[i][1] - 0x1a + top,
                                0x10);
                        }
                    }
                    if (DAT_GameCore::instance.skirmishTrailMonthsTakenOrChicken[i] != -1200) {
                        if (i == 0x12 || i == 0x22) {
                            iconShift = iconShift + 4;
                        }
                        MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending,
                            DAT_TextureRenderCoreObject::ptr)(OpenSHC::IO::Graphics::GID_SKIRMISH_TRAIL_ICONS,
                            DAT_MissionDefinedData::instance.SkirmishTrailIconOffsets[i] + 0x2d + iconShift,
                            DAT_MissionDefinedData::instance.SkirmishTrailMissionPositions[i][0] + left,
                            DAT_MissionDefinedData::instance.SkirmishTrailMissionPositions[i][1] + top, 0x10);
                    }
                    if (i == DAT_GameCore::instance.skirmishTrailProgress) {
                        // the label of mission 35 does not fit at 800x600
                        if (i == 0x22
                            && DAT_WindowAndDirectDraw::instance.currentGameResolution
                                == OpenSHC::Rendering::SRE_800x600) {
                            MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                                DAT_TextureRenderCoreObject::ptr)((OpenSHC::DE::SHCDE::eGM)0xcc, lordFrame + 0x39,
                                DAT_MissionDefinedData::instance.SkirmishTrailMissionPositions[0x22][0] - 0x14 + left,
                                DAT_MissionDefinedData::instance.SkirmishTrailMissionPositions[0x22][1] - 0x1a + top);
                        } else {
                            MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                                DAT_TextureRenderCoreObject::ptr)((OpenSHC::DE::SHCDE::eGM)0xcc, lordFrame + 0x39,
                                DAT_MissionDefinedData::instance.SkirmishTrailMissionPositions[i][0] + 10 + left,
                                DAT_MissionDefinedData::instance.SkirmishTrailMissionPositions[i][1] - 0x1a + top);
                        }
                    }
                    if (DAT_GameCore::instance.skirmishTrailMonthsTakenOrChicken[i] != -1200) {
                        MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                            DAT_TextureRenderCoreObject::ptr)((OpenSHC::DE::SHCDE::eGM)0xcc,
                            DAT_MissionDefinedData::instance.SkirmishTrailIconOffsets[i] + 0x21 + iconShift,
                            DAT_MissionDefinedData::instance.SkirmishTrailMissionPositions[i][0] + left,
                            DAT_MissionDefinedData::instance.SkirmishTrailMissionPositions[i][1] + top);
                    } else {
                        DAT_RenderedUnitOwner::instance = 0;
                        DAT_CurrentlyRenderedSpriteID::instance
                            = DAT_MissionDefinedData::instance.SkirmishTrailMissionRenderData[i][0];
                        MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                            DAT_TextureRenderCoreObject::ptr)((OpenSHC::DE::SHCDE::eGM)DAT_MissionDefinedData::instance
                                                                  .SkirmishTrailMissionRenderData[i][0],
                            DAT_MissionDefinedData::instance.SkirmishTrailMissionRenderData[i][1],
                            DAT_MissionDefinedData::instance.SkirmishTrailMissionRenderData[i][2]
                                + DAT_MissionDefinedData::instance.SkirmishTrailMissionPositions[i][0] + left,
                            DAT_MissionDefinedData::instance.SkirmishTrailMissionRenderData[i][3]
                                + DAT_MissionDefinedData::instance.SkirmishTrailMissionPositions[i][1] + top);
                    }
                }
                int const progress = DAT_GameCore::instance.skirmishTrailProgress;
                if (progress == DAT_GameCore::instance.furthestSkirmishTrailMission || progress == 0x31) {
                    MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending,
                        DAT_TextureRenderCoreObject::ptr)(OpenSHC::IO::Graphics::GID_SKIRMISH_TRAIL_ICONS,
                        lordFrame + 0x5e,
                        DAT_MissionDefinedData::instance.SkirmishTrailMissionPositions[progress][0] + 10 + left,
                        DAT_MissionDefinedData::instance.SkirmishTrailMissionPositions[progress][1] - 0x1a + top, 0x10);
                    MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                        DAT_TextureRenderCoreObject::ptr)((OpenSHC::DE::SHCDE::eGM)0xcc, lordFrame + 0x39,
                        DAT_MissionDefinedData::instance.SkirmishTrailMissionPositions[progress][0] + 10 + left,
                        DAT_MissionDefinedData::instance.SkirmishTrailMissionPositions[progress][1] - 0x1a + top);
                }
                // animated marker on the furthest mission reached
                int next = DAT_GameCore::instance.furthestSkirmishTrailMission;
                if (next > 0x31) {
                    next = 0x31;
                }
                int const mapX = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth
                    - DAT_TextureRenderCoreObject::instance.gmFileHeaderColorpaletteArray[0xcc].originX;
                int const mapY = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight
                    - DAT_TextureRenderCoreObject::instance.gmFileHeaderColorpaletteArray[0xcc].originY;
                if (next != DAT_GameCore::instance.skirmishTrailProgress) {
                    MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending,
                        DAT_TextureRenderCoreObject::ptr)(OpenSHC::IO::Graphics::GID_SKIRMISH_TRAIL_ICONS, frame + 0x11,
                        DAT_MissionDefinedData::instance.SkirmishTrailMissionPositions[next][0] + mapX,
                        DAT_MissionDefinedData::instance.SkirmishTrailMissionPositions[next][1] + mapY, 0x10);
                }
                MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                    DAT_TextureRenderCoreObject::ptr)((OpenSHC::DE::SHCDE::eGM)0xcc, frame + 1,
                    DAT_MissionDefinedData::instance.SkirmishTrailMissionPositions[next][0] + mapX,
                    DAT_MissionDefinedData::instance.SkirmishTrailMissionPositions[next][1] + mapY);
                DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                // "<number>. <trail name>"
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                    DAT_GameCore::instance.skirmishTrailProgress + 1,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 10,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x10, OpenSHC::Text::TTA_LEFT, 0xccfaff,
                    0x10, FALSE, 0);
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(".",
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xb,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x10, OpenSHC::Text::TTA_LEFT, 0xccfaff,
                    0x10, TRUE, 0);
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset, DAT_TextManagerObject::ptr)(
                        OpenSHC::DE::SHCDE::TEXT_TRAIL_NAMES_CRU, DAT_GameCore::instance.skirmishTrailProgress + 1),
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0x10,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x10, OpenSHC::Text::TTA_LEFT, 0xccfaff,
                    0x10, TRUE, 0);
                // the year the mission starts in
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                    DAT_GameCore::instance.skirmishTrailStartDateInMonths[DAT_GameCore::instance.skirmishTrailProgress]
                        / 12,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0x10,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x30, OpenSHC::Text::TTA_LEFT, 0xccfaff,
                    0x12, FALSE, 0);
                if (DAT_TextManagerObject::instance.gameLanguage != OpenSHC::Text::GL_GERMAN) {
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        " A.D.", DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0x11,
                        DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x30, OpenSHC::Text::TTA_LEFT,
                        0xccfaff, 0x12, TRUE, 0);
                } else {
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        " n. Chr.", DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0x11,
                        DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x30, OpenSHC::Text::TTA_LEFT,
                        0xccfaff, 0x12, TRUE, 0);
                }
                // the date reached so far
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                    (int)DAT_GameCore::instance.skirmishTrailYearReached / 12,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0x2b7,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x10, OpenSHC::Text::TTA_LEFT, 0xccfaff,
                    0x11, FALSE, 0);
                int const monthY = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x10;
                int const monthX = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0x2b2;
                int const month = (int)DAT_GameCore::instance.skirmishTrailYearReached % 12;
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_MONTHS, month),
                    monthX, monthY, OpenSHC::Text::TTA_RIGHT, 0xccfaff, 0x11, FALSE, 0);
                if (DAT_TextManagerObject::instance.gameLanguage != OpenSHC::Text::GL_GERMAN) {
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        " A.D.", DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 700,
                        DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x15, OpenSHC::Text::TTA_LEFT,
                        0xccfaff, 0x12, TRUE, 0);
                } else {
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        " n. Chr.", DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 700,
                        DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x15, OpenSHC::Text::TTA_LEFT,
                        0xccfaff, 0x12, TRUE, 0);
                }
                if (DAT_GameCore::instance.furthestSkirmishTrailMission == 0x32) {
                    // "Crusader Trail Completed!"
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE, 6),
                        DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xdc,
                        DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x23e, OpenSHC::Text::TTA_CENTER,
                        0xccfaff, 0x12, FALSE, 0);
                }
            } else if (DAT_GameCore::instance.currentTrailType == OpenSHC::Game::TT_WARCHEST) {
                for (int i = 0; i < DAT_GameCore::instance.furthestWarchestTrailMission; i++) {
                    if (i >= 0x1d) {
                        break;
                    }
                    if (i == DAT_GameCore::instance.warchestTrailProgress) {
                        MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending,
                            DAT_TextureRenderCoreObject::ptr)(OpenSHC::IO::Graphics::GID_SKIRMISH_TRAIL_ICONS,
                            lordFrame + 0x5e,
                            DAT_MissionDefinedData::instance.WarchestTrailMissionPositions[i][0] + 10 + left,
                            DAT_MissionDefinedData::instance.WarchestTrailMissionPositions[i][1] - 0x1a + top, 0x10);
                    }
                    if (DAT_GameCore::instance.warchestTrailMonthsTakenOrChicken[i] != -1200) {
                        MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending,
                            DAT_TextureRenderCoreObject::ptr)(OpenSHC::IO::Graphics::GID_SKIRMISH_TRAIL_ICONS,
                            DAT_MissionDefinedData::instance.SkirmishTrailIconOffsets[i] + 0x2d,
                            DAT_MissionDefinedData::instance.WarchestTrailMissionPositions[i][0] + left,
                            DAT_MissionDefinedData::instance.WarchestTrailMissionPositions[i][1] + top, 0x10);
                    }
                    if (i == DAT_GameCore::instance.warchestTrailProgress) {
                        MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                            DAT_TextureRenderCoreObject::ptr)((OpenSHC::DE::SHCDE::eGM)0xcc, lordFrame + 0x39,
                            DAT_MissionDefinedData::instance.WarchestTrailMissionPositions[i][0] + 10 + left,
                            DAT_MissionDefinedData::instance.WarchestTrailMissionPositions[i][1] - 0x1a + top);
                    }
                    if (DAT_GameCore::instance.warchestTrailMonthsTakenOrChicken[i] != -1200) {
                        MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                            DAT_TextureRenderCoreObject::ptr)((OpenSHC::DE::SHCDE::eGM)0xcc,
                            DAT_MissionDefinedData::instance.SkirmishTrailIconOffsets[i] + 0x21,
                            DAT_MissionDefinedData::instance.WarchestTrailMissionPositions[i][0] + left,
                            DAT_MissionDefinedData::instance.WarchestTrailMissionPositions[i][1] + top);
                    } else {
                        DAT_RenderedUnitOwner::instance = 0;
                        DAT_CurrentlyRenderedSpriteID::instance
                            = DAT_MissionDefinedData::instance.SkirmishTrailMissionRenderData[i][0];
                        MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                            DAT_TextureRenderCoreObject::ptr)((OpenSHC::DE::SHCDE::eGM)DAT_MissionDefinedData::instance
                                                                  .SkirmishTrailMissionRenderData[i][0],
                            DAT_MissionDefinedData::instance.SkirmishTrailMissionRenderData[i][1],
                            DAT_MissionDefinedData::instance.WarchestTrailMissionPositions[i][0]
                                + DAT_MissionDefinedData::instance.SkirmishTrailMissionRenderData[i][2] + left,
                            DAT_MissionDefinedData::instance.WarchestTrailMissionPositions[i][1]
                                + DAT_MissionDefinedData::instance.SkirmishTrailMissionRenderData[i][3] + top);
                    }
                }
                int const progress = DAT_GameCore::instance.warchestTrailProgress;
                if (progress == DAT_GameCore::instance.furthestWarchestTrailMission || progress == 0x1d) {
                    MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending,
                        DAT_TextureRenderCoreObject::ptr)(OpenSHC::IO::Graphics::GID_SKIRMISH_TRAIL_ICONS,
                        lordFrame + 0x5e,
                        DAT_MissionDefinedData::instance.WarchestTrailMissionPositions[progress][0] + 10 + left,
                        DAT_MissionDefinedData::instance.WarchestTrailMissionPositions[progress][1] - 0x1a + top, 0x10);
                    MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                        DAT_TextureRenderCoreObject::ptr)((OpenSHC::DE::SHCDE::eGM)0xcc, lordFrame + 0x39,
                        DAT_MissionDefinedData::instance.WarchestTrailMissionPositions[progress][0] + 10 + left,
                        DAT_MissionDefinedData::instance.WarchestTrailMissionPositions[progress][1] - 0x1a + top);
                }
                // animated marker on the furthest mission reached
                int next = DAT_GameCore::instance.furthestWarchestTrailMission;
                if (next > 0x1d) {
                    next = 0x1d;
                }
                int const mapX = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth
                    - DAT_TextureRenderCoreObject::instance.gmFileHeaderColorpaletteArray[0xcc].originX;
                int const mapY = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight
                    - DAT_TextureRenderCoreObject::instance.gmFileHeaderColorpaletteArray[0xcc].originY;
                if (next != DAT_GameCore::instance.warchestTrailProgress) {
                    MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending,
                        DAT_TextureRenderCoreObject::ptr)(OpenSHC::IO::Graphics::GID_SKIRMISH_TRAIL_ICONS, frame + 0x11,
                        DAT_MissionDefinedData::instance.WarchestTrailMissionPositions[next][0] + mapX,
                        DAT_MissionDefinedData::instance.WarchestTrailMissionPositions[next][1] + mapY, 0x10);
                }
                MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                    DAT_TextureRenderCoreObject::ptr)((OpenSHC::DE::SHCDE::eGM)0xcc, frame + 1,
                    DAT_MissionDefinedData::instance.WarchestTrailMissionPositions[next][0] + mapX,
                    DAT_MissionDefinedData::instance.WarchestTrailMissionPositions[next][1] + mapY);
                DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                // "<number>. <trail name>"
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                    DAT_GameCore::instance.warchestTrailProgress + 0x33,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 10,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x10, OpenSHC::Text::TTA_LEFT, 0xccfaff,
                    0x10, FALSE, 0);
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(".",
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xb,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x10, OpenSHC::Text::TTA_LEFT, 0xccfaff,
                    0x10, TRUE, 0);
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset, DAT_TextManagerObject::ptr)(
                        OpenSHC::DE::SHCDE::TEXT_TRAIL_NAMES_CRU, DAT_GameCore::instance.warchestTrailProgress + 0x33),
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0x10,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x10, OpenSHC::Text::TTA_LEFT, 0xccfaff,
                    0x10, TRUE, 0);
                // the year the mission starts in
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                    DAT_GameCore::instance.warchestTrailStartDatesInMonths[DAT_GameCore::instance.warchestTrailProgress]
                        / 12,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0x10,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x30, OpenSHC::Text::TTA_LEFT, 0xccfaff,
                    0x12, FALSE, 0);
                if (DAT_TextManagerObject::instance.gameLanguage != OpenSHC::Text::GL_GERMAN) {
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        " A.D.", DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0x11,
                        DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x30, OpenSHC::Text::TTA_LEFT,
                        0xccfaff, 0x12, TRUE, 0);
                } else {
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        " n. Chr.", DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0x11,
                        DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x30, OpenSHC::Text::TTA_LEFT,
                        0xccfaff, 0x12, TRUE, 0);
                }
                // the date reached so far
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                    (int)DAT_GameCore::instance.warchestTrailYearReached / 12,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0x2b7,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x10, OpenSHC::Text::TTA_LEFT, 0xccfaff,
                    0x11, FALSE, 0);
                int const monthY = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x10;
                int const monthX = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0x2b2;
                int const month = (int)DAT_GameCore::instance.warchestTrailYearReached % 12;
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_MONTHS, month),
                    monthX, monthY, OpenSHC::Text::TTA_RIGHT, 0xccfaff, 0x11, FALSE, 0);
                if (DAT_TextManagerObject::instance.gameLanguage != OpenSHC::Text::GL_GERMAN) {
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        " A.D.", DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 700,
                        DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x15, OpenSHC::Text::TTA_LEFT,
                        0xccfaff, 0x12, TRUE, 0);
                } else {
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        " n. Chr.", DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 700,
                        DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x15, OpenSHC::Text::TTA_LEFT,
                        0xccfaff, 0x12, TRUE, 0);
                }
                if (DAT_GameCore::instance.furthestWarchestTrailMission == 0x1e) {
                    // "Crusader Trail Completed!"
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE, 6),
                        DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xdc,
                        DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x23e, OpenSHC::Text::TTA_CENTER,
                        0xccfaff, 0x12, FALSE, 0);
                }
            } else if (DAT_GameCore::instance.currentTrailType == OpenSHC::Game::TT_EXTREME) {
                for (int i = 0; i < DAT_GameCore::instance.furthestExtremeTrailMission; i++) {
                    if (i >= 0x13) {
                        break;
                    }
                    if (i == DAT_GameCore::instance.extremeTrailProgress) {
                        MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending,
                            DAT_TextureRenderCoreObject::ptr)(OpenSHC::IO::Graphics::GID_SKIRMISH_TRAIL_ICONS,
                            lordFrame + 0x5e,
                            DAT_MissionDefinedData::instance.ExtremeTrailMissionPositions[i][0] + 10 + left,
                            DAT_MissionDefinedData::instance.ExtremeTrailMissionPositions[i][1] - 0x1a + top, 0x10);
                    }
                    if (DAT_GameCore::instance.extremeTrailMonthsTakenOrChicken[i] != -1200) {
                        MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending,
                            DAT_TextureRenderCoreObject::ptr)(OpenSHC::IO::Graphics::GID_SKIRMISH_TRAIL_ICONS,
                            DAT_MissionDefinedData::instance.SkirmishTrailIconOffsets[i] + 0x2d,
                            DAT_MissionDefinedData::instance.ExtremeTrailMissionPositions[i][0] + left,
                            DAT_MissionDefinedData::instance.ExtremeTrailMissionPositions[i][1] + top, 0x10);
                    }
                    if (i == DAT_GameCore::instance.extremeTrailProgress) {
                        MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                            DAT_TextureRenderCoreObject::ptr)((OpenSHC::DE::SHCDE::eGM)0xcc, lordFrame + 0x39,
                            DAT_MissionDefinedData::instance.ExtremeTrailMissionPositions[i][0] + 10 + left,
                            DAT_MissionDefinedData::instance.ExtremeTrailMissionPositions[i][1] - 0x1a + top);
                    }
                    if (DAT_GameCore::instance.extremeTrailMonthsTakenOrChicken[i] != -1200) {
                        MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                            DAT_TextureRenderCoreObject::ptr)((OpenSHC::DE::SHCDE::eGM)0xcc,
                            DAT_MissionDefinedData::instance.SkirmishTrailIconOffsets[i] + 0x21,
                            DAT_MissionDefinedData::instance.ExtremeTrailMissionPositions[i][0] + left,
                            DAT_MissionDefinedData::instance.ExtremeTrailMissionPositions[i][1] + top);
                    } else {
                        DAT_RenderedUnitOwner::instance = 0;
                        DAT_CurrentlyRenderedSpriteID::instance
                            = DAT_MissionDefinedData::instance.SkirmishTrailMissionRenderData[i][0];
                        MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                            DAT_TextureRenderCoreObject::ptr)((OpenSHC::DE::SHCDE::eGM)DAT_MissionDefinedData::instance
                                                                  .SkirmishTrailMissionRenderData[i][0],
                            DAT_MissionDefinedData::instance.SkirmishTrailMissionRenderData[i][1],
                            DAT_MissionDefinedData::instance.ExtremeTrailMissionPositions[i][0] + left
                                + DAT_MissionDefinedData::instance.SkirmishTrailMissionRenderData[i][2],
                            DAT_MissionDefinedData::instance.ExtremeTrailMissionPositions[i][1]
                                + DAT_MissionDefinedData::instance.SkirmishTrailMissionRenderData[i][3] + top);
                    }
                }
                int const progress = DAT_GameCore::instance.extremeTrailProgress;
                if (progress == DAT_GameCore::instance.furthestExtremeTrailMission || progress == 0x13) {
                    MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending,
                        DAT_TextureRenderCoreObject::ptr)(OpenSHC::IO::Graphics::GID_SKIRMISH_TRAIL_ICONS,
                        lordFrame + 0x5e,
                        DAT_MissionDefinedData::instance.ExtremeTrailMissionPositions[progress][0] + 10 + left,
                        DAT_MissionDefinedData::instance.ExtremeTrailMissionPositions[progress][1] - 0x1a + top, 0x10);
                    MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                        DAT_TextureRenderCoreObject::ptr)((OpenSHC::DE::SHCDE::eGM)0xcc, lordFrame + 0x39,
                        DAT_MissionDefinedData::instance.ExtremeTrailMissionPositions[progress][0] + 10 + left,
                        DAT_MissionDefinedData::instance.ExtremeTrailMissionPositions[progress][1] - 0x1a + top);
                }
                // animated marker on the furthest mission reached
                int next = DAT_GameCore::instance.furthestExtremeTrailMission;
                if (next > 0x13) {
                    next = 0x13;
                }
                int const mapX = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth
                    - DAT_TextureRenderCoreObject::instance.gmFileHeaderColorpaletteArray[0xcc].originX;
                int const mapY = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight
                    - DAT_TextureRenderCoreObject::instance.gmFileHeaderColorpaletteArray[0xcc].originY;
                if (next != DAT_GameCore::instance.extremeTrailProgress) {
                    MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGMWithBlending,
                        DAT_TextureRenderCoreObject::ptr)(OpenSHC::IO::Graphics::GID_SKIRMISH_TRAIL_ICONS, frame + 0x11,
                        DAT_MissionDefinedData::instance.ExtremeTrailMissionPositions[next][0] + mapX,
                        DAT_MissionDefinedData::instance.ExtremeTrailMissionPositions[next][1] + mapY, 0x10);
                }
                MACRO_CALL_MEMBER(OpenSHC::UI::Rendering::TextureRenderCore_Func::renderGM,
                    DAT_TextureRenderCoreObject::ptr)((OpenSHC::DE::SHCDE::eGM)0xcc, frame + 1,
                    DAT_MissionDefinedData::instance.ExtremeTrailMissionPositions[next][0] + mapX,
                    DAT_MissionDefinedData::instance.ExtremeTrailMissionPositions[next][1] + mapY);
                DAT_TextureRenderCoreObject::instance.drawBufferChoiceValue = OpenSHC::Rendering::Enums::RT_MAP_GAME;
                // "<number>. <trail name>"
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                    DAT_GameCore::instance.extremeTrailProgress + 1,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 10,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x10, OpenSHC::Text::TTA_LEFT, 0xccfaff,
                    0x10, FALSE, 0);
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(".",
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xb,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x10, OpenSHC::Text::TTA_LEFT, 0xccfaff,
                    0x10, TRUE, 0);
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    MACRO_CALL_MEMBER(
                        OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset, DAT_TextManagerObject::ptr)(
                        OpenSHC::DE::SHCDE::TEXT_TRAIL_NAMES_CRU, DAT_GameCore::instance.extremeTrailProgress + 0x51),
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0x10,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x10, OpenSHC::Text::TTA_LEFT, 0xccfaff,
                    0x10, TRUE, 0);
                // the year the mission starts in
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                    DAT_GameCore::instance.extremeTrailStartDatesInMonths[DAT_GameCore::instance.extremeTrailProgress]
                        / 12,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0x10,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x30, OpenSHC::Text::TTA_LEFT, 0xccfaff,
                    0x12, FALSE, 0);
                if (DAT_TextManagerObject::instance.gameLanguage != OpenSHC::Text::GL_GERMAN) {
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        " A.D.", DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0x11,
                        DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x30, OpenSHC::Text::TTA_LEFT,
                        0xccfaff, 0x12, TRUE, 0);
                } else {
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        " n. Chr.", DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0x11,
                        DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x30, OpenSHC::Text::TTA_LEFT,
                        0xccfaff, 0x12, TRUE, 0);
                }
                // the date reached so far
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderNumberToScreen2, DAT_TextManagerObject::ptr)(
                    (int)DAT_GameCore::instance.extremeTrailYearReached / 12,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0x2b7,
                    DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x10, OpenSHC::Text::TTA_LEFT, 0xccfaff,
                    0x11, FALSE, 0);
                int const monthY = DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x10;
                int const monthX = DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0x2b2;
                int const month = (int)DAT_GameCore::instance.extremeTrailYearReached % 12;
                MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                        DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_MONTHS, month),
                    monthX, monthY, OpenSHC::Text::TTA_RIGHT, 0xccfaff, 0x11, FALSE, 0);
                if (DAT_TextManagerObject::instance.gameLanguage != OpenSHC::Text::GL_GERMAN) {
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        " A.D.", DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 700,
                        DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x15, OpenSHC::Text::TTA_LEFT,
                        0xccfaff, 0x12, TRUE, 0);
                } else {
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        " n. Chr.", DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 700,
                        DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x15, OpenSHC::Text::TTA_LEFT,
                        0xccfaff, 0x12, TRUE, 0);
                }
                if (DAT_GameCore::instance.furthestExtremeTrailMission == 0x1e) {
                    // "Crusader Trail Completed!"
                    MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::renderTextToScreen, DAT_TextManagerObject::ptr)(
                        MACRO_CALL_MEMBER(OpenSHC::Text::TextManager_Func::getTextStringInGroupAtOffset,
                            DAT_TextManagerObject::ptr)(OpenSHC::DE::SHCDE::TEXT_SKIRMISH_CHOOSE, 6),
                        DAT_WindowAndDirectDraw::instance.mainMenuBorderWidth + 0xdc,
                        DAT_WindowAndDirectDraw::instance.mainMenuBorderHeight + 0x23e, OpenSHC::Text::TTA_CENTER,
                        0xccfaff, 0x12, FALSE, 0);
                }
            }
        }
    }
}
}
