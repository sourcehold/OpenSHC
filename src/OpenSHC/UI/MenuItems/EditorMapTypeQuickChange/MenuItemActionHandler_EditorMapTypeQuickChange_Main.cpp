#include "../EditorMapTypeQuickChange.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/WildlifeState.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/Map/MapConstants.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/DAT_WildlifeState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004AC020
        // FUNCTION: STRONGHOLDCRUSADER 0x004ABEB0
        void EditorMapTypeQuickChange::MenuItemActionHandler_EditorMapTypeQuickChange_Main(int button)
        {
            switch (button) {
            case 0: // 0 to 2: editable, playable, mission
            case 1:
            case 2:
                DAT_GameCore.U3_mapLockedState = button;
                return;
            case 3:
            case 4:
            case 5:
            case 6:
                // 3 to 6: siege, invasion, economic, just build
                if (!DAT_MapPropertiesState.mapHasCertainEvent()) {
                    DAT_MapPropertiesState.SEC_U3_MapType2_1 = button - 3;
                }
                return;
            case 10: // single or multiplayer
                DAT_GameCore.U2_mapType_singleOrMulti = 0;
                return;
            case 11:
                DAT_GameCore.U2_mapType_singleOrMulti = 1;
                return;
            case 20:
            case 21:
            case 22:
            case 23: {
                DAT_TileMapState.resetAreaBasedOnLogicalLayer();
                // No else: button is 20 to 23 here (an else keeping button: reccmp 100.0% -> 94.5%)
                int mapSize;
                // the sizes in turn (a switch: reccmp 100.0% -> 85.5%)
                if (button == 20) {
                    mapSize = OpenSHC::Map::MC_MAP_SIZE_160;
                } else if (button == 21) {
                    mapSize = OpenSHC::Map::MC_MAP_SIZE_200;
                } else if (button == 22) {
                    mapSize = OpenSHC::Map::MC_MAP_SIZE_300;
                } else if (button == 23) {
                    mapSize = OpenSHC::Map::MC_MAP_SIZE_400;
                }
                DAT_TileMapState.mapSize = mapSize;
                DAT_TileMapState.resetHeightAndMapBorders(mapSize);
                DAT_TileMapState.resetAreaBasedOnLogicalLayer();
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
                return;
            }
            }
        }

    }
}
}
