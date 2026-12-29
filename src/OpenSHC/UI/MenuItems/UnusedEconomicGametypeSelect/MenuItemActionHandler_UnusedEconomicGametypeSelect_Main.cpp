#include "../UnusedEconomicGametypeSelect.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_BlendingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_MapMissionType.hpp"
#include "OpenSHC/Globals/INT_00b95b64.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00425CD0
        // FUNCTION: STRONGHOLDCRUSADER 0x00425C20
        void UnusedEconomicGametypeSelect::MenuItemActionHandler_UnusedEconomicGametypeSelect_Main(int button)
        {
            switch (button) {
            case 1:
                DAT_GameCore.gameSuspended = 0;
                DAT_GameState.mapAndTime.difficulty = DAT_GameCore.missionDifficulty2;
                DAT_GameCore.switchToMenuView(UI::Enums::MVT_UNUSED_ECONOMIC_MISSION_SELECT, 0);
                for (int i = 0; i < countof(DAT_BlendingDefinedData.PlayerSlotUnitColor); ++i) {
                    DAT_BlendingDefinedData.PlayerSlotUnitColor[i]
                        = DAT_BlendingDefinedData.DefaultPlayerSlotUnitColor[i];
                }
                return;
            case 2:
                DAT_GameCore.missionNumber1to20 = 0;
                DAT_GameCore.gameMode_2 = Game::GM_CUSTOM_MAP;
                DAT_GameCore.xbowProducible_logic = 1;
                DAT_GameCore.pikeProducible_logic = 1;
                DAT_GameCore.swordProducible_logic = 1;
                DAT_GameCore.bowProducible_logic = 1;
                DAT_GameCore.spearProducible_logic = 1;
                DAT_GameCore.maceProducible_logic = 1;
                DAT_GameState.resetTeams();
                DAT_MapMissionType = 1;
                INT_00b95b64 = 1;
                TCHAR_CLEAR(DAT_GameCore.standaloneFilename);
                DAT_GameState.mapAndTime.difficulty = DAT_GameCore.missionDifficulty_1;
                DAT_GameCore.switchToMenuView(UI::Enums::MVT_SINGLEPLAYER_MAP_CHOICE, 0);
                for (int i = 0; i < countof(DAT_BlendingDefinedData.PlayerSlotUnitColor); ++i) {
                    DAT_BlendingDefinedData.PlayerSlotUnitColor[i]
                        = DAT_BlendingDefinedData.DefaultPlayerSlotUnitColor[i];
                }
                return;
            case 3:
                DAT_GameCore.missionNumber1to20 = 0;
                DAT_GameCore.gameMode_2 = Game::GM_CUSTOM_MAP;
                DAT_GameCore.xbowProducible_logic = 1;
                DAT_GameCore.pikeProducible_logic = 1;
                DAT_GameCore.swordProducible_logic = 1;
                DAT_GameCore.bowProducible_logic = 1;
                DAT_GameCore.spearProducible_logic = 1;
                DAT_GameCore.maceProducible_logic = 1;
                DAT_GameState.resetTeams();
                DAT_MapMissionType = 0;
                INT_00b95b64 = 1;
                TCHAR_CLEAR(DAT_GameCore.standaloneFilename);
                DAT_GameState.mapAndTime.difficulty = DAT_GameCore.missionDifficulty_0;
                DAT_GameCore.switchToMenuView(UI::Enums::MVT_SINGLEPLAYER_MAP_CHOICE, 0);
                for (int i = 0; i < countof(DAT_BlendingDefinedData.PlayerSlotUnitColor); ++i) {
                    DAT_BlendingDefinedData.PlayerSlotUnitColor[i]
                        = DAT_BlendingDefinedData.DefaultPlayerSlotUnitColor[i];
                }
                return;
            case 5:
                DAT_GameCore.switchToMenuView(UI::Enums::MVT_MAIN_MENU, 0);
            }
        }

    }
}
}
