#include "../NewMapMapsize.func.hpp"

#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/WildlifeState.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Map/MapLockState.hpp"
#include "OpenSHC/UI/Enums/MenuModalType.hpp"
#include "OpenSHC/UI/Enums/MenuViewType.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_MenuModalComposition1.hpp"
#include "OpenSHC/Globals/DAT_MenuTextInputState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/DAT_WildlifeState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042F9F0
        // FUNCTION: STRONGHOLDCRUSADER 0x0042F940
        void NewMapMapsize::MenuItemActionHandler_NewMapMapsize_Buttons(int button)
        {
            if (DAT_MenuTextInputState.currentModalDialog != OpenSHC::UI::Enums::MMT_NO_MENU) {
                return;
            }
            if (DAT_MenuModalComposition1.activeModalDialogID != OpenSHC::UI::Enums::MMT_NONE) {
                return;
            }
            // buttons 1 to 4 make a map of that size (set after the returns: quick_diff 0.9704 -> 0.9586)
            int mapSize = OpenSHC::Map::MC_MAP_SIZE_400;
            if (button <= 0) {
                return;
            }
            if (button > 4) {
                if (button == 7) {
                    DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_CUSTOM_SCENARIOS, 0);
                }
                return;
            }
            if (button == 1) {
                mapSize = OpenSHC::Map::MC_MAP_SIZE_160;
            } else if (button == 2) {
                mapSize = OpenSHC::Map::MC_MAP_SIZE_200;
            } else if (button == 3) {
                mapSize = OpenSHC::Map::MC_MAP_SIZE_300;
            }
            DAT_TileMapState.mapSize = mapSize;
            DAT_TileMapState.resetHeightAndMapBorders(mapSize);
            DAT_PathFindingState.toggleUpdateSeparateAreaTileMap = 1;
            DAT_PathFindingState.updatePathLinkageLayerForEachBuildingAtEachTile();
            DAT_PathFindingState.updateSeparateAreaTileMap(1);
            DAT_BuildingsState.updatePathLinkageLayerForAllBuildings();
            DAT_TileMapState.forceUpdateMacroLayerFlag = 1;
            DAT_TileMapState.field_0x55487c = 200;
            DAT_TileMapState.forceFullTileMapRedraw();
            DAT_GameState.processGameTick();
            for (int row = 0; row < 40; ++row) {
                DAT_WildlifeState.updateWildlifeGrid(row);
            }
            DAT_WildlifeState.updateWildlife();
            DAT_WildlifeState.updateSection1034Info();
            DAT_WildlifeState.updateNofFpoints();
            DAT_MinimapViewState.setTileColorsDependingOnMapSize(0, 100);
            DAT_MinimapViewState.setMapPropertyDependingOnMapSize(0, 100);
            DAT_ViewportRenderState.setViewportBasedOnMapSize();
            DAT_GameCore.descriptionUseStringTable = FALSE;
            DAT_GameCore.U3_mapLockedState = OpenSHC::Map::MLS_EDITABLE;
            TCHAR_CLEAR(DAT_GameCore.temporaryTextBufferOfSize1000);
            // both arms the same; the original still compares (one call: quick_diff 0.9704 -> 0.7636)
            if (DAT_GameCore.U2_mapType_singleOrMulti == 1) {
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_MAP_EDITOR_PROPERTIES, 0);
            } else {
                DAT_GameCore.switchToMenuView(OpenSHC::UI::Enums::MVT_MAP_EDITOR_PROPERTIES, 0);
            }
            DAT_GameCore.mapLoadedForEditor = TRUE;
        }

    }
}
}
