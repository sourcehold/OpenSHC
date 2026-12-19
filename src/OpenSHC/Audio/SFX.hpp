/**
  THIS FILE IS AUTO GENERATED
  Communicate changes to the dev team (e.g. via a Pull Request).
  Changes get lost otherwise.

  path: 'OpenSHC/Audio/SFX.hpp'
*/

#pragma once

namespace OpenSHC {
namespace Audio {
    namespace SFX {

        int __cdecl ComputePlayerRankingPoints(int playerID);

        void __cdecl ProcessUnitValueLoss(int value);

        void __cdecl ProcessUnitLossData(int lossValue, int playerID);

        void __cdecl VersionUpgradeDestroyedBuildingCountData(int param_1);

        int __cdecl UpdateUnitLossSpeechFeedback_RelativeValueForGenie(int larger, int smaller);

        int __cdecl ComputePlayerRanking(int playerID);

        void __cdecl UpdateUnitLossSpeechFeedback();

        int __cdecl ComputeCurrentPlayerRanking();

    } // namespace SFX
} // namespace Audio
} // namespace OpenSHC
