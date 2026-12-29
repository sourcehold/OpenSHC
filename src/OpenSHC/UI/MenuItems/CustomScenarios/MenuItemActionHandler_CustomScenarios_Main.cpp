#include "../CustomScenarios.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/UI/MenuItems/NewMapMaptype.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_BlendingDefinedData.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_MapMissionType.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/INT_00b95b64.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004409B0
        // FUNCTION: STRONGHOLDCRUSADER 0x00440770
        void CustomScenarios::MenuItemActionHandler_CustomScenarios_Main(int button)
        {
            switch (button) {
            case 1:
                DAT_MenuTextInputState.dialogResult = 0;
                DAT_MenuTextInputState.redrawMenuOnDialogClose = 1;
                DAT_MenuTextInputState.activateLoadOrSaveMapUI(UI::Enums::MMT_LOAD_MAP);
                return;
            case 2:
                // Crusader Extreme makes both new maps the way of the multiplayer map
#ifndef OPENSHC_EXTREME
                OpenSHC::UI::MenuItems::NewMapMaptype::InitializeBasicMap();
                DAT_GameCore.U2_mapType_singleOrMulti = 0;
                DAT_GameCore.switchToMenuView(UI::Enums::MVT_NEW_MAP_MAPTYPE, 0);
                for (int i = 0; i < countof(DAT_BlendingDefinedData.PlayerSlotUnitColor); ++i) {
                    DAT_BlendingDefinedData.PlayerSlotUnitColor[i]
                        = DAT_BlendingDefinedData.DefaultPlayerSlotUnitColor[i];
                }
                return;
#endif
            case 3:
                OpenSHC::UI::MenuItems::NewMapMaptype::InitializeBasicMap();
                DAT_GameCore.U2_mapType_singleOrMulti = 1;
                DAT_GameCore.switchToMenuView(UI::Enums::MVT_NEW_MAP_MAPSIZE, 0);
                for (int i = 0; i < countof(DAT_BlendingDefinedData.PlayerSlotUnitColor); ++i) {
                    DAT_BlendingDefinedData.PlayerSlotUnitColor[i]
                        = DAT_BlendingDefinedData.DefaultPlayerSlotUnitColor[i];
                }
                return;
            case 4:
                DAT_GameCore.missionNumber1to20 = 0;
                DAT_GameCore.gameMode_2 = Game::GM_CUSTOM_MAP;
                DAT_GameCore.xbowProducible_logic = 1;
                DAT_GameCore.pikeProducible_logic = 1;
                DAT_GameCore.swordProducible_logic = 1;
                DAT_GameCore.bowProducible_logic = 1;
                DAT_GameCore.spearProducible_logic = 1;
                DAT_GameCore.maceProducible_logic = 1;
                DAT_GameState.resetTeams();
                DAT_MapMissionType = 3;
                INT_00b95b64 = 1;
                TCHAR_CLEAR(DAT_GameCore.standaloneFilename);
                DAT_GameState.mapAndTime.difficulty = DAT_GameCore.missionDifficulty_3;
                DAT_GameCore.menuTabToSwitchTo.tabType = 1;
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
