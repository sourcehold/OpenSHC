#include "../LobbyMenu.func.hpp"

#include "OpenSHC/AI/AIVState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"

#include "OpenSHC/Globals/DAT_00b960dc.hpp"
#include "OpenSHC/Globals/DAT_00b960f8.hpp"
#include "OpenSHC/Globals/DAT_AIVState.hpp"
#include "OpenSHC/Globals/DAT_ButtonBackgroundBlendStrength.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_RenderingDefinedData2.hpp"
#include "OpenSHC/Globals/DAT_StartGold.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DWORD_00b95b1c.hpp"
#include "OpenSHC/Globals/INT_00b95950.hpp"
#include "OpenSHC/Globals/INT_00b95958.hpp"
#include "OpenSHC/Globals/INT_00b95960.hpp"
#include "OpenSHC/Globals/INT_00b95ab8.hpp"
#include "OpenSHC/Globals/INT_00b960b0.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00427570
        // FUNCTION: STRONGHOLDCRUSADER 0x004274F0
        void LobbyMenu::InitSkirmishLobbyData()
        {
            DAT_AIVState.hostChecksLobbyAIVAvailability();
            DAT_GameSynchronyState.skirmishRelated1 = -1;
            DAT_GameSynchronyState.DAT_MapSelectionRelativeSelected = -1;
            DAT_GameSynchronyState.reparseMaps = TRUE;
            DAT_GameSynchronyState.mapExistenceAckCountdown = 0;
            DAT_GameCore.mapU4Int0 = 0;
            DAT_TileMapState.setupAllMapSections();
            DAT_GameState.resetTeams();
            TCHAR_CLEAR(DAT_GameSynchronyState.mapName);
            TCHAR_CLEAR(DAT_GameCore.mapDescription);
            DAT_GameCore.mapDescUseStringTableIndex = 0;
            memset(DAT_MinimapViewState.loadedMiniMap, 0, sizeof(DAT_MinimapViewState.loadedMiniMap));
            DAT_ButtonBackgroundBlendStrength = 32;
            DAT_00b960dc = -3;
            DWORD_00b95b1c = timeGetTime();
            memset(
                DAT_GameSynchronyState.playerPositionsArray, -10, sizeof(DAT_GameSynchronyState.playerPositionsArray));
            INT_00b95960 = -1;
            INT_00b95950 = -1;
            INT_00b960b0 = -1;
            DAT_GameCore.gameMode_2 = Game::GM_SKIRMISH_AND_MULTIPLAYER;
#ifdef OPENSHC_EXTREME
            DAT_GameSynchronyState.lobbyMapSortOrder = 4;
#else
            DAT_GameSynchronyState.lobbyMapSortOrder = 6;
#endif
            INT_00b95ab8 = 0;
            for (int i = 0; i < countof(DAT_GameSynchronyState.skirmishIntensityRelatedArray); ++i) {
                DAT_GameSynchronyState.skirmishIntensityRelatedArray[i]
                    = DAT_RenderingDefinedData2
                          .SkirmishIntensityRelatedArray[0][DAT_GameSynchronyState.skirmishTechLevel][i];
            }
            for (int i = 0; i < countof(DAT_GameSynchronyState.skirmishBalanceRelatedArrayUnk1); ++i) {
                DAT_GameSynchronyState.skirmishBalanceRelatedArrayUnk1[i]
                    = DAT_RenderingDefinedData2
                          .SkirmishIntensityRelatedArray2[DAT_GameSynchronyState.skirmishTechLevel][i];
            }
            DAT_GameSynchronyState.skirmishStartGold = DAT_StartGold[DAT_GameSynchronyState.skirmishTechLevel / 2];
            for (int i = 0; i < countof(DAT_GameSynchronyState.DAT_ChatMessageReceiverArray); ++i) {
                DAT_GameSynchronyState.DAT_ChatMessageReceiverArray[i] = 1;
            }
            if (DAT_GameSynchronyState.isHost) {
                memset(DAT_GameSynchronyState.DAT_PlayerGroupArray, -1,
                    sizeof(DAT_GameSynchronyState.DAT_PlayerGroupArray));
                DAT_GameSynchronyState.reorderTeamsAndPositions();
            }
            INT_00b95958 = 0;
            DAT_00b960f8 = 0;
        }

    }
}
}
