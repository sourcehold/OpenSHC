#include "../SkirmishLobbySetupStructure.func.hpp"

#include "OpenSHC/Game.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/INT_00b960b0.hpp"

#ifdef UNICODE
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"

#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"
#endif

namespace OpenSHC {
namespace Game {
    namespace Skirmish {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00490170
        // FUNCTION: STRONGHOLDCRUSADER 0x00490060
        void SkirmishLobbySetupStructure::restoreSkirmishLobbySetup()
        {
            DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes = this->mapu4int2;
            this->mbr_0x4 = DAT_GameState.mapAndTime.skirmishFogOfWar;
#ifdef UNICODE
            DAT_WideCharMultiByteState.multiByteToWideCharacter(DAT_GameSynchronyState.mapName, this->mapName);
#else
            strcpy(DAT_GameSynchronyState.mapName, this->mapName);
#endif
            DAT_GameSynchronyState.DAT_RoundTableOrderArray[0] = this->roundTableOrderArray[0];
            DAT_GameSynchronyState.DAT_PlayerGroupArray[0] = this->playerGroupArray[0];
            DAT_GameSynchronyState.currentAIArray[0] = this->currentAIArray[0];
            DAT_GameSynchronyState.aiVariationArray[0] = this->aiVariationArray[0];
            DAT_GameSynchronyState.DAT_RoundTableOrderArray[1] = this->roundTableOrderArray[1];
            DAT_GameSynchronyState.DAT_PlayerGroupArray[1] = this->playerGroupArray[1];
            DAT_GameSynchronyState.currentAIArray[1] = this->currentAIArray[1];
            DAT_GameSynchronyState.aiVariationArray[1] = this->aiVariationArray[1];
            DAT_GameSynchronyState.DAT_RoundTableOrderArray[2] = this->roundTableOrderArray[2];
            DAT_GameSynchronyState.DAT_PlayerGroupArray[2] = this->playerGroupArray[2];
            DAT_GameSynchronyState.currentAIArray[2] = this->currentAIArray[2];
            DAT_GameSynchronyState.aiVariationArray[2] = this->aiVariationArray[2];
            DAT_GameSynchronyState.DAT_RoundTableOrderArray[3] = this->roundTableOrderArray[3];
            DAT_GameSynchronyState.DAT_PlayerGroupArray[3] = this->playerGroupArray[3];
            DAT_GameSynchronyState.currentAIArray[3] = this->currentAIArray[3];
            DAT_GameSynchronyState.aiVariationArray[3] = this->aiVariationArray[3];
            DAT_GameSynchronyState.DAT_RoundTableOrderArray[4] = this->roundTableOrderArray[4];
            DAT_GameSynchronyState.DAT_PlayerGroupArray[4] = this->playerGroupArray[4];
            DAT_GameSynchronyState.currentAIArray[4] = this->currentAIArray[4];
            DAT_GameSynchronyState.aiVariationArray[4] = this->aiVariationArray[4];
            DAT_GameSynchronyState.DAT_RoundTableOrderArray[5] = this->roundTableOrderArray[5];
            DAT_GameSynchronyState.DAT_PlayerGroupArray[5] = this->playerGroupArray[5];
            DAT_GameSynchronyState.currentAIArray[5] = this->currentAIArray[5];
            DAT_GameSynchronyState.aiVariationArray[5] = this->aiVariationArray[5];
            DAT_GameSynchronyState.DAT_RoundTableOrderArray[6] = this->roundTableOrderArray[6];
            DAT_GameSynchronyState.DAT_PlayerGroupArray[6] = this->playerGroupArray[6];
            DAT_GameSynchronyState.currentAIArray[6] = this->currentAIArray[6];
            DAT_GameSynchronyState.aiVariationArray[6] = this->aiVariationArray[6];
            DAT_GameSynchronyState.DAT_RoundTableOrderArray[7] = this->roundTableOrderArray[7];
            DAT_GameSynchronyState.DAT_PlayerGroupArray[7] = this->playerGroupArray[7];
            DAT_GameSynchronyState.currentAIArray[7] = this->currentAIArray[7];
            DAT_GameSynchronyState.aiVariationArray[7] = this->aiVariationArray[7];
            DAT_GameSynchronyState.DAT_RoundTableOrderArray[8] = this->roundTableOrderArray[8];
            DAT_GameSynchronyState.DAT_PlayerGroupArray[8] = this->playerGroupArray[8];
            DAT_GameSynchronyState.currentAIArray[8] = this->currentAIArray[8];
            DAT_GameSynchronyState.aiVariationArray[8] = this->aiVariationArray[8];
            // Match-driven: the two loops (unrolled by the compiler) give the inlined strcpy's address temporary a
            // symbol number that puts the source pointer first in its store address
            for (int slot = 0; slot < countof(DAT_GameSynchronyState.playerPositionsArray); ++slot) {
                DAT_GameSynchronyState.playerPositionsArray[slot] = (&this->slot1Position)[slot];
            }
            DAT_GameSynchronyState.currentPlayerSlotID = this->currentPlayerSlotID;
            DAT_GameSynchronyState.skirmishCurrentAdvantageBalance = this->currentAdvantageBalance;
            DAT_GameSynchronyState.skirmishGameIntensityType = this->currentAdvantageGroup;
            DAT_GameSynchronyState.skirmishTechLevel = this->mbr_0x80;
            for (int player = 0; player < countof(this->playerLordTypeArray); ++player) {
                DAT_GameCore.selectedLordTypes[player] = this->playerLordTypeArray[player];
            }
            DAT_GameCore.field_0x2340 = this->mbr_0xf0;
            DAT_GameCore.selectedLordType = this->selectedLordType;
            DAT_GameSynchronyState.skirmishDefaultPopularity = this->popularity;
            DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected = this->mapSelectionRelativeSelected;
            DAT_GameSynchronyState.DAT_MapSelectionScrollOffset = this->mapSelectionScrollOffset;
            DAT_GameSynchronyState.lobbyMapSortOrder = this->mbr_0xfc;
            INT_00b960b0 = DAT_GameSynchronyState.DAT_MapSelectionScrollOffset
                + DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected;
            DAT_GameSynchronyState.reorderTeamsAndPositions();
        }

    }
}
}
