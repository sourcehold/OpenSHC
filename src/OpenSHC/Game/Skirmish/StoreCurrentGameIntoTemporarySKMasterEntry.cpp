#include "../Skirmish.func.hpp"

#include "OpenSHC/UI/GreatestLord.func.hpp"
#include "OpenSHC/UI/MenuItems/RankingGames.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_SkMasterDataEntry.hpp"

#ifdef UNICODE
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"

#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"
#endif

namespace OpenSHC {
namespace Game {
    namespace Skirmish {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004D1950
        // FUNCTION: STRONGHOLDCRUSADER 0x004D1700
        BOOLEnum StoreCurrentGameIntoTemporarySKMasterEntry(int score)
        {
            DAT_SkMasterDataEntry.score = score;
#ifdef UNICODE
            DAT_WideCharMultiByteState.wideCharToMultiByteComplete(
                DAT_SkMasterDataEntry.mapName, DAT_GameSynchronyState.mapName);
#else
            strcpy(DAT_SkMasterDataEntry.mapName, DAT_GameSynchronyState.mapName);
#endif
            DAT_SkMasterDataEntry.skMasterScore = OpenSHC::UI::MenuItems::RankingGames::ComputeSkMasterScore(
                DAT_GameSynchronyState.currentPlayerSlotID);
            int activePlayerCount = 0;
            for (int player = 1; player < countof(DAT_GameSynchronyState.finalResults.active); ++player) {
                if (DAT_GameSynchronyState.finalResults.active[player] == 0) {
                    break;
                }
                ++activePlayerCount;
            }
            DAT_SkMasterDataEntry.activePlayerCount = activePlayerCount;
            for (int player = 1; player < countof(DAT_SkMasterDataEntry.array1); ++player) {
                DAT_SkMasterDataEntry.array1[player] = DAT_GameState.mapAndTime.playerGroupArray[player];
            }
            for (int player = 1; player < countof(DAT_SkMasterDataEntry.aiArray); ++player) {
                DAT_SkMasterDataEntry.aiArray[player] = DAT_GameSynchronyState.currentAIArray[player];
            }
            for (int player = 1; player < countof(DAT_SkMasterDataEntry.aliveArray); ++player) {
                DAT_SkMasterDataEntry.aliveArray[player] = DAT_GameState.mapAndTime.playerIsAlive[player];
            }
            DAT_SkMasterDataEntry.lordType = DAT_GameCore.selectedLordType;
            Skirmish::StoreLocalTime();
            DAT_SkMasterDataEntry.results = DAT_GameSynchronyState.finalResults;
            return TRUE;
        }

    }
}
}
