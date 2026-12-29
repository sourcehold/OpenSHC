#include "../SkirmishLobbySetupStructure.func.hpp"

#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"

#ifdef UNICODE
#include "OpenSHC/Util/WideCharMultiByteState.func.hpp"

#include "OpenSHC/Globals/DAT_WideCharMultiByteState.hpp"
#endif

namespace OpenSHC {
namespace Game {
    namespace Skirmish {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00486D00
        // FUNCTION: STRONGHOLDCRUSADER 0x00486C40
        void SkirmishLobbySetupStructure::commitSkirmishSettings()
        {
            this->mapu4int2 = DAT_GameSynchronyState.skirmishAutoSaveEveryMinutes;
            this->mbr_0x4 = DAT_GameState.mapAndTime.skirmishFogOfWar;
#ifdef UNICODE
            DAT_WideCharMultiByteState.wideCharToMultiByteComplete(this->mapName, DAT_GameSynchronyState.mapName);
#else
            strcpy(this->mapName, DAT_GameSynchronyState.mapName);
#endif
            for (int player = 0; player < countof(this->roundTableOrderArray); ++player) {
                this->roundTableOrderArray[player] = DAT_GameSynchronyState.DAT_RoundTableOrderArray[player];
                this->playerGroupArray[player] = DAT_GameSynchronyState.DAT_PlayerGroupArray[player];
                this->currentAIArray[player] = DAT_GameSynchronyState.currentAIArray[player];
                this->aiVariationArray[player] = DAT_GameSynchronyState.aiVariationArray[player];
            }
            this->slot1Position = DAT_GameSynchronyState.playerPositionsArray[0];
            this->slot2Position = DAT_GameSynchronyState.playerPositionsArray[1];
            this->slot3Position = DAT_GameSynchronyState.playerPositionsArray[2];
            this->slot4Position = DAT_GameSynchronyState.playerPositionsArray[3];
            this->slot5Position = DAT_GameSynchronyState.playerPositionsArray[4];
            this->slot6Position = DAT_GameSynchronyState.playerPositionsArray[5];
            this->slot7Position = DAT_GameSynchronyState.playerPositionsArray[6];
            this->slot8Position = DAT_GameSynchronyState.playerPositionsArray[7];
            this->currentPlayerSlotID = DAT_GameSynchronyState.currentPlayerSlotID;
            this->currentAdvantageBalance = DAT_GameSynchronyState.skirmishCurrentAdvantageBalance;
            this->currentAdvantageGroup = DAT_GameSynchronyState.skirmishGameIntensityType;
            this->mbr_0x80 = DAT_GameSynchronyState.skirmishTechLevel;
            for (int player = 0; player < countof(this->playerLordTypeArray); ++player) {
                this->playerLordTypeArray[player] = DAT_GameCore.selectedLordTypes[player];
            }
            this->mbr_0xf0 = DAT_GameCore.field_0x2340;
            this->selectedLordType = DAT_GameCore.selectedLordType;
            this->popularity = DAT_GameSynchronyState.skirmishDefaultPopularity;
            this->mapSelectionRelativeSelected = DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected;
            this->mapSelectionScrollOffset = DAT_GameSynchronyState.DAT_MapSelectionScrollOffset;
            this->mbr_0xfc = DAT_GameSynchronyState.lobbyMapSortOrder;
        }

    }
}
}
