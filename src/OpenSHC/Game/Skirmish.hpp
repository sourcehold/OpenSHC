/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Game/Skirmish.hpp'
*/

#pragma once

#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"
namespace OpenSHC {
namespace Game {
    namespace Skirmish {

        using OpenSHC::WindowsHelper::Enums::BOOLEnum;

        void __cdecl SetupSkirmishMode(int skirmishTrailMission);

        void __cdecl LoadSkirmishCampaignData(int missionID);

        void __cdecl StoreLocalTime();

        BOOLEnum __cdecl StoreCurrentGameIntoTemporarySKMasterEntry(int score);

        void __cdecl ReadSkMasters2();

        void __cdecl WriteSkMasters2();

        void __cdecl StoreGameIntoSKMasters(int score);

        void __cdecl SkirmishLeaderboard_DeleteEntry(int index);

    } // namespace Skirmish
} // namespace Game
} // namespace OpenSHC
