/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/UI/DisplayElements.hpp'
*/

#pragma once

#include "OpenSHC/UI/DisplayElement.hpp"
#include "OpenSHC/UI/Enums/DisplayElementID.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "WinDef.h"
namespace OpenSHC {
namespace UI {
    namespace DisplayElements {

        using OpenSHC::UI::DisplayElement;
        using OpenSHC::UI::Enums::DisplayElementID;
        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        DisplayElement* __cdecl FindDisplayElementWithID(int elementID);

        void __cdecl CheckDisplayElementByIDAndSetForUnlimitedDisplay(
            DisplayElementID displayElementID, dword elementState);

        void __cdecl ShowDisplayElementForDuration(DisplayElementID elementId, dword elementState, int displayDuration);

        void __cdecl ToggleDisplayElementUnlimited(DisplayElementID displayElementID, uint toggleValue);

        BOOLEnum __cdecl GetIfDisplayElementStateNotZero(DisplayElementID displayElementID);

        void __cdecl RenderActiveDisplayElements();

        void __cdecl RenderInGameChatDisplayElement(int posX, int posY, DWORD elementState);

        void __cdecl RenderResourceMissing1DisplayElement(int posX, int posY, DWORD elementState);

        void __cdecl RenderResourceMissing2DisplayElement(int posX, int posY, DWORD elementState);

        void __cdecl RenderDebugNumbersDisplayElement(int posX, int posY, DWORD elementState);

        void __cdecl RenderAIAttackRecomputeTimeDisplayElement(int posX, int posY, DWORD elementState);

        void __cdecl RenderMissionNumberDisplayElement(int posX, int posY, DWORD MissionNumPlus1Unk);

        void __cdecl RenderNoTreeGrowthTextDisplayElement(int posX, int posY, DWORD elementState);

        void __cdecl RenderInGameWinDefeatWindowDisplayElement(int posX, int posY, DWORD elementState);

        void __cdecl RenderMissionWinDefeatBannerDisplayElement(int posX, int posY, DWORD winDefeatState);

        void __cdecl RenderConnectionLostResyncDisplayElement(int posX, int posY, DWORD elementState);

        void __cdecl RenderPlayerInfoOnHoverDisplayElement(int posX, int posY, DWORD elementState);

        void __cdecl RenderGameSpeedTextDisplayElement(int posX, int posY, DWORD elementState);

        void __cdecl RenderPlayerSkirmishPointsDisplayElement(int posX, int posY, DWORD elementState);

        void __cdecl RenderPeopleLeftToPlaceDisplayElement(int posX, int posY, DWORD elementState);

        void __cdecl RenderAndPlayKeepAndGranaryPlacementInfoDisplayElement(
            int posX, int posY, DWORD whichBuildingIsMissing);

        void __cdecl RenderPlayerPingDisplayElement(int posX, int posY, DWORD elementState);

        void __cdecl RenderGamePausedTextDisplayElement(int posX, int posY, DWORD elementState);

        void __cdecl RenderTimeUntilVictoryDisplayElement(int posX, int posY, DWORD elementState);

        void __cdecl RenderNoRushDisplayElement(int posX, int posY, DWORD elementState);

        void __cdecl RenderTimeUntilDefeatDisplayElement(int posX, int posY, DWORD elementState);

        void __cdecl RenderPlayerNotRespondingDisplayElement(int posX, int posY, DWORD elementState);

    } // namespace DisplayElements
} // namespace UI
} // namespace OpenSHC
