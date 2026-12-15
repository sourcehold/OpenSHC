/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/Drawing.func.hpp'
*/

#pragma once

#include "OpenSHC/UI/Drawing.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "WinDef.h"
#include "ddraw.h"
#include "winnt.h"
namespace OpenSHC {
namespace UI {
    namespace Drawing_Func {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        MACRO_FUNCTION_RESOLVER(
            void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00424BE0, &OpenSHC::UI::Drawing::DrawOuterMenuBorder)
        DrawOuterMenuBorder;

        MACRO_FUNCTION_RESOLVER(
            void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00433260, &OpenSHC::UI::Drawing::RenderScribeFrame)
        RenderScribeFrame;

        MACRO_FUNCTION_RESOLVER(
            void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00433780, &OpenSHC::UI::Drawing::RenderGoldValue)
        RenderGoldValue;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int xPos, int yPos, int valueUnk, BOOLEnum otherImageFlagUnk), false,
            Address::SHC_3BB0A8C1_0x00433C20, &OpenSHC::UI::Drawing::TransformAndRenderPercentage)
        TransformAndRenderPercentage;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int unitID, int xPos, int yPos), false, Address::SHC_3BB0A8C1_0x0043CC30,
            &OpenSHC::UI::Drawing::RenderPeasantMenu_CurrentActionUnk)
        RenderPeasantMenu_CurrentActionUnk;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004410D0,
            &OpenSHC::UI::Drawing::DisplayMapDescriptionAndAllocatePlayersToSlots)
        DisplayMapDescriptionAndAllocatePlayersToSlots;

        MACRO_FUNCTION_RESOLVER(
            void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x0044E510, &OpenSHC::UI::Drawing::InitBlendFilterArraysUnk)
        InitBlendFilterArraysUnk;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00452900,
            &OpenSHC::UI::Drawing::RenderTerrainTilesCenterPiece)
        RenderTerrainTilesCenterPiece;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004640D0,
            &OpenSHC::UI::Drawing::RenderCurrentNotActiveButtonWithPossibleAlphaTexOnCurrentSurfaceUnk)
        RenderCurrentNotActiveButtonWithPossibleAlphaTexOnCurrentSurfaceUnk;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004641A0,
            &OpenSHC::UI::Drawing::RenderButtonImageWithBlending)
        RenderButtonImageWithBlending;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00464300,
            &OpenSHC::UI::Drawing::RenderCurrentButtonOnScreenMenu)
        RenderCurrentButtonOnScreenMenu;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int blendStrengthUnk), false, Address::SHC_3BB0A8C1_0x00464370,
            &OpenSHC::UI::Drawing::RenderCurrentButtonToScreenMenuWithBlendingUnk)
        RenderCurrentButtonToScreenMenuWithBlendingUnk;

        MACRO_FUNCTION_RESOLVER(uint(__cdecl*)(int red, int green, int blue), false, Address::SHC_3BB0A8C1_0x00467850,
            &OpenSHC::UI::Drawing::TransformToCurrentModeColor)
        TransformToCurrentModeColor;

        MACRO_FUNCTION_RESOLVER(
            void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x00467890, &OpenSHC::UI::Drawing::InitializeColors)
        InitializeColors;

        MACRO_FUNCTION_RESOLVER(HRESULT(__stdcall*)(DDSURFACEDESC* displayDesc, LPVOID userParam), false,
            Address::SHC_3BB0A8C1_0x00467BC0, &OpenSHC::UI::Drawing::EnumDisplayModesCallback)
        EnumDisplayModesCallback;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int progressValueUnk), false, Address::SHC_3BB0A8C1_0x00493690,
            &OpenSHC::UI::Drawing::RenderLoadAndSaveBar)
        RenderLoadAndSaveBar;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int textNumInGroup), false, Address::SHC_3BB0A8C1_0x004BA910,
            &OpenSHC::UI::Drawing::RenderScenarioButtonWithText)
        RenderScenarioButtonWithText;

        MACRO_FUNCTION_RESOLVER(
            void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004D5810, &OpenSHC::UI::Drawing::RenderGreatestLordScreen)
        RenderGreatestLordScreen;

        MACRO_FUNCTION_RESOLVER(
            int(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004D76A0, &OpenSHC::UI::Drawing::RenderMissionObjectivesUnk)
        RenderMissionObjectivesUnk;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int imageID, int x, int y), false, Address::SHC_3BB0A8C1_0x004D8AE0,
            &OpenSHC::UI::Drawing::RenderPlayerAvatars)
        RenderPlayerAvatars;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int loadedGfxIndex, int xPosInMenuRect, int yPosInMenuRect), false,
            Address::SHC_3BB0A8C1_0x004DA570, &OpenSHC::UI::Drawing::RenderGfxHelperUnk)
        RenderGfxHelperUnk;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int gfxIndex, int x, int y, int blendStrength), false,
            Address::SHC_3BB0A8C1_0x004DA640, &OpenSHC::UI::Drawing::RenderMenuGfxHelper)
        RenderMenuGfxHelper;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int loadedMenuStringIndex, int xPos, int yPos, int maxWidth, uint color,
                                    int fontSize, BOOLEnum isSingleLine),
            false, Address::SHC_3BB0A8C1_0x004DA670, &OpenSHC::UI::Drawing::DrawLoadedMenuStringHelper)
        DrawLoadedMenuStringHelper;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int loadedMenuStringIndex, int xPos, int yPos, int maxWidth, uint color,
                                    int fontSize, BOOLEnum isSingleLine, int blendStrength),
            false, Address::SHC_3BB0A8C1_0x004DA6E0, &OpenSHC::UI::Drawing::DrawLoadedMenuStringHelperWithBlending)
        DrawLoadedMenuStringHelperWithBlending;

        MACRO_FUNCTION_RESOLVER(
            void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004DAFB0, &OpenSHC::UI::Drawing::RenderTextPageProgressBar)
        RenderTextPageProgressBar;

        MACRO_FUNCTION_RESOLVER(void(__cdecl*)(int param_1), false, Address::SHC_3BB0A8C1_0x004DB0D0,
            &OpenSHC::UI::Drawing::DisplayFullScreenTextPage)
        DisplayFullScreenTextPage;

        MACRO_FUNCTION_RESOLVER(
            void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004DB490, &OpenSHC::UI::Drawing::RenderHistoryBookEdgeUnk)
        RenderHistoryBookEdgeUnk;

        MACRO_FUNCTION_RESOLVER(
            void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004F4070, &OpenSHC::UI::Drawing::RenderNoViewsFoundWarning)
        RenderNoViewsFoundWarning;

        MACRO_FUNCTION_RESOLVER(
            void(__cdecl*)(), false, Address::SHC_3BB0A8C1_0x004F6210, &OpenSHC::UI::Drawing::RenderCurrentMenuView)
        RenderCurrentMenuView;

    } // namespace Drawing_Func
} // namespace UI
} // namespace OpenSHC
