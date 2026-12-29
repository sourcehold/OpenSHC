#include "../NewMapMaptype.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/UI/Drawing/TextureRenderCore.func.hpp"
#include "OpenSHC/UI/MenuViews/General.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/string-literals.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TextureRenderCoreObject.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace UI {
    namespace MenuItems {

        // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0042F040
        // FUNCTION: STRONGHOLDCRUSADER 0x0042F010
        void NewMapMaptype::InitializeBasicMap()
        {
            DAT_GameCore.isInGame = FALSE;
            DAT_TextureRenderCoreObject.totalLoadedGfx = 0;
            // "frontend_builder2.tgx"
            DAT_TextureRenderCoreObject.loadGfxFile(s_frontend_builder2_tgx_005a206c);
            DAT_GameState.clearMapAndTimeAndPlayerData();
            DAT_GameState.clearSignpostData();
            DAT_TileMapState.setupAllMapSections();
            DAT_TileMapState.resetHeightAndMapBorders(DAT_TileMapState.mapSize);
            DAT_PathFindingState.toggleUpdateSeparateAreaTileMap = 1;
            DAT_PathFindingState.updatePathLinkageLayerForEachBuildingAtEachTile();
            DAT_PathFindingState.updateSeparateAreaTileMap(1);
            DAT_BuildingsState.updatePathLinkageLayerForAllBuildings();
            DAT_TileMapState.forceFullTileMapRedraw();
            DAT_MinimapViewState.setTileColorsDependingOnMapSize(0, 100);
            DAT_MinimapViewState.setMapPropertyDependingOnMapSize(0, 100);
            DAT_GameState.mapAndTime.editScenarioExtraOptions = 0;
            DAT_ViewportRenderState.setViewportBasedOnMapSize();
            DAT_GameCore.descriptionUseStringTable = 0;
            TCHAR_CLEAR(DAT_GameCore.temporaryTextBufferOfSize1000);
            DAT_TileMapState.unitPlacementCount = 1;
            DAT_MapPropertiesState.setStartingYearAndStartingResources();
            DAT_TribesState.clearAnimalSpawnLocations();
            DAT_GameCore.mapU4Int3_balanced = 0;
            for (int i = 0; i < 7; ++i) {
                DAT_MapPropertiesState.barracksRecruitability.array.barracksRecruitability[i] = 1;
                DAT_MapPropertiesState.SEC_MercRecruitable[i] = 1;
            }
            DAT_MapPropertiesState.SEC_XbowProducible_save = 1;
            DAT_MapPropertiesState.SEC_BowProducible_save = 1;
            DAT_MapPropertiesState.SEC_PikeProducible_save = 1;
            DAT_MapPropertiesState.SEC_SpearProducible_save = 1;
            DAT_MapPropertiesState.SEC_SwordProducible_save = 1;
            DAT_MapPropertiesState.SEC_MaceProducible_save = 1;
            DAT_GameCore.mapU4Int1 = 0;
            OpenSHC::UI::MenuViews::General::LoadTGX_shc_back();
        }

    }
}
}
