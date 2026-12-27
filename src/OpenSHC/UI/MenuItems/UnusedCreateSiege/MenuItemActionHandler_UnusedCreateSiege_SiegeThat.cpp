#include "../UnusedCreateSiege.func.hpp"

#include "OpenSHC/AI/AICState.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/IO/FilePackager.func.hpp"
#include "OpenSHC/IO/ResourceManager.func.hpp"
#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/UI/MenuItems/MapEditorLandscaping.func.hpp"
#include "OpenSHC/UI/MenuTextInputState.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Game/Resources/ResourceType.hpp"
#include "OpenSHC/IO/FileResourceType.hpp"
#include "OpenSHC/Map/MapLockState.hpp"
#include "OpenSHC/Map/MapType2.hpp"
#include "OpenSHC/Map/MappersEnum.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MapDefinedData.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_ResourceManager.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/FilePackagerObj.hpp"
#include "OpenSHC/Globals/INT_00b95f68.hpp"
#include "OpenSHC/Globals/INT_00b960e4.hpp"
#include "OpenSHC/Globals/INT_00b960ec.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00443A10
        // FUNCTION: STRONGHOLDCRUSADER 0x004437E0
        void UnusedCreateSiege::MenuItemActionHandler_UnusedCreateSiege_SiegeThat(int button)
        {
            switch (button) {
            case 5:
                if (INT_00b95f68) {
                    DAT_MenuTextInputState.DAT_MenuOptionsActionParameter = 43;
                    DAT_MenuTextInputState.activateModalDialogAndClearText(OpenSHC::UI::Enums::MMT_QUIT_DIALOG);
                    break;
                }
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_CUSTOM_SCENARIOS, 0);
                break;
            case 4:
                DAT_TileMapState.setupAllMapSections();
                DAT_ResourceManager.resolveResourceFileName(
                    // "mission22.map"
                    OpenSHC::IO::FRT_MAPS, STR_Mission22Map);
                FilePackagerObj.readMapOrSavFile(DAT_MapDefinedData.MapSectionAddressArray);
                DAT_GameCore.section1095 = 0;
                DAT_TileMapState.prepareMap();
                DAT_GameState.resetGameStateForNewMap();
                DAT_UnitsState.lastSelectedUnitID = 0;
                DAT_UnitsState.deselectAllUnitsOneByOne();
                DAT_UnitsState.clearSelectionCountsAndPlayerIDs();
                // the slot is read at each store: with a local, ecx for the call below is loaded before them
                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                    .startResources[OpenSHC::Game::Resources::RT_GOLD] = 1500;
                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID]
                    .startResources[OpenSHC::Game::Resources::RT_STONE] = 1000;
                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].pitchDitchTileCount = 0;
                DAT_MapPropertiesState.SEC_U3_MapType2_1 = OpenSHC::Map::MT_SIEGE;
                DAT_GameState.playerDataArray[DAT_GameSynchronyState.currentPlayerSlotID].moatTileCount = 0;
                DAT_GameCore.mapU4Int1 = 1;
                INT_00b960ec = TRUE;
                DAT_MapPropertiesState.importTradingCosts();
                DAT_TroopValueState.clearAttackInfo();
                DAT_AICState.recomputeAIZonerLayer();
                // case 4 goes on into case 6
            case 6:
                INT_00b95f68 = TRUE;
                DAT_TileMapState.currentMapperCommand = OpenSHC::Map::M_MAPPER_NULL;
                DAT_GameCore.gameMode_2 = OpenSHC::Game::GM_SIEGE_THAT;
                DAT_GameCore.missionNumber1to20 = 27;
                DAT_UnitsState.deselectAllUnitsOneByOne();
                DAT_UnitsState.clearSelectionCountsAndPlayerIDs();
                DAT_GameSynchronyState.currentPlayerFullIDArray[1] = 1;
                DAT_GameSynchronyState.currentPlayerSlotID = 1;
                DAT_GameCore.missionNumber1to20 = 31;
                OpenSHC::UI::MenuItems::MapEditorLandscaping::MenuItemActionHandler_MapEditorLandscaping_GeneralButtons(
                    OpenSHC::Map::M_MAPPER_TOMAIN);
                INT_00b960ec = TRUE;
                break;
            case 2:
                DAT_MenuTextInputState.redrawMenuOnDialogClose = 1;
                DAT_MenuTextInputState.loadOrSaveMap(OpenSHC::UI::Enums::MMT_LOAD_MAP);
                INT_00b960ec = TRUE;
                break;
            case 35:
                if (INT_00b960ec) {
                    DAT_MapPropertiesState.SEC_U3_MapType2_1 = OpenSHC::Map::MT_SIEGE;
                    DAT_MapPropertiesState.determineScenarioMissionTypeAndResetEvents();
                    DAT_MenuTextInputState.redrawMenuOnDialogClose = 1;
                    DAT_MenuTextInputState.field_0xa4 = 0;
                    DAT_GameCore.U3_mapLockedState = OpenSHC::Map::MLS_EDITABLE;
                    DAT_MenuTextInputState.loadOrSaveMap(OpenSHC::UI::Enums::MMT_SAVE_MAP);
                    INT_00b960e4 = TRUE;
                }
                break;
            case 36:
                if (INT_00b960ec) {
                    DAT_MapPropertiesState.SEC_U3_MapType2_1 = OpenSHC::Map::MT_SIEGE;
                    DAT_MapPropertiesState.determineScenarioMissionTypeAndResetEvents();
                    DAT_MenuTextInputState.redrawMenuOnDialogClose = 1;
                    DAT_MenuTextInputState.field_0xa4 = 0;
                    DAT_GameCore.U3_mapLockedState = OpenSHC::Map::MLS_PLAYABLE;
                    DAT_MenuTextInputState.activateLoadOrSaveMapUI(OpenSHC::UI::Enums::MMT_SAVE_MAP);
                    INT_00b960e4 = TRUE;
                }
                break;
            }
        }

    }
}
}
