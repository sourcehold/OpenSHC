#include "../TileMapState.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/Global.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_AICState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/DAT_WallAndPitchState.hpp"
#include "OpenSHC/Globals/DAT_WindowAndDirectDraw.hpp"
#include "OpenSHC/Globals/GMFirstPictureIndex.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Map::LogicHelpers::L_BORDER;
    using OpenSHC::Map::LogicHelpers::L_BORDER_EDGE;

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00512480
    // FUNCTION: STRONGHOLDCRUSADER 0x00512100
    void TileMapState::setupAllMapSections()
    {
        this->temporaryTerrainTypeIndex = 0;
        this->SEC_Section1052 = 0;
        this->SEC_Section1053 = 0;
        this->SEC_Section1054 = 0;
        this->setupTileMapSections();
        DAT_WallAndPitchState.countdown = 0;
        DAT_ViewportRenderState.setTileSystemMemoryLookupArrays();
        DAT_ViewportRenderState.tweakValidTilesToExcludeMapBorders();
        DAT_ViewportRenderState.setupViewport(
            0, 0, DAT_WindowAndDirectDraw.resolutionX, DAT_WindowAndDirectDraw.resolutionY - 128);
        this->setupLogicalMapBorders();
        this->updateShowHiLayerOrResetChangedLayer();

        for (int tile = 0; tile < countof(this->LogicLayer); tile++) {
            if (this->LogicLayer[tile] == L_BORDER) {
                this->GfxLayer[tile] = GMFirstPictureIndex[2];
            } else if (this->LogicLayer[tile] == L_BORDER_EDGE) {
                this->GfxLayer[tile] = GMFirstPictureIndex[2] + 1;
            } else {
                this->GfxLayer[tile] = GMFirstPictureIndex[2] + 2;
            }
        }

        DAT_LowLevelMemory.fillMemory_ShortValue(MC_MAP_TILES_COUNT, 1, this->PillarGFXLayer);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->HeightLayer), 8, this->HeightLayer);
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(this->DefaultHeightLayer), 8, this->DefaultHeightLayer);
        DAT_PathFindingState.searchGeneration = 1;
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(DAT_TileMapState.WalkLayer), 0, DAT_TileMapState.WalkLayer);
        DAT_PathFindingState.setChangedLayerZeroBasedOn40x40Layer(0);
        this->updateLogicAndMiscDisplayLayers();
        this->updateGfxLayer();
        this->updateGFXLayers();
        this->resetMoatArray();
        this->resetPitchDitchArray();
        this->toggleFlatView(FALSE);
        DAT_TileMapState.field_0x5548d0 = 0;
        DAT_TileMapState.flatViewToggleValue2 = FALSE;
        DAT_BuildingsState.clearBuildings();
        DAT_LandscapeState.clearRocksAndTrees();
        DAT_LandscapeState.resetWind();
        ((void(__fastcall*)(OpenSHC::Map::Units::UnitsState*))OpenSHC::Global::DoNothing)(&DAT_UnitsState);
        DAT_UnitsState.clearAllUnits();
        DAT_TribesState.clearAllTribes();
        DAT_GameState.clearMapAndTimeAndPlayerData();
        DAT_GameState.resetVariousCountsAndStatisticsAndStartGoodsAndResources();
        DAT_GameState.clearCurrentResourcesAndStrongWalls();
        DAT_GameState.initializeGameStateAfterMapLoad();
        DAT_GameState.fillWith0xFF();
        DAT_TribesState.clearAnimalSpawnLocations();

        for (int tribe = 0; tribe < countof(DAT_AICState.tribeIDArray); tribe++) {
            DAT_AICState.tribeIDArray[tribe] = 0;
            DAT_AICState.tribeUIDArray[tribe] = 0;
        }
        ((void(__fastcall*)(OpenSHC::Map::Units::UnitsState*))OpenSHC::Global::DoNothing)(&DAT_UnitsState);
        ((void(__fastcall*)(OpenSHC::Map::LandscapeState*))OpenSHC::Global::DoNothing)(&DAT_LandscapeState);
        DAT_EntityState.clearEntityArrayAndSeagullArray();
        this->markAllTilesAndSectionsChanged();
        this->forceUpdateLogicalAndMiscDisplayLayers = TRUE;
        this->forceUpdateTextureTilemap = TRUE;
        this->forceUpdateGFXLayers = TRUE;
        this->forceUpdateMacroLayerFlag = TRUE;
        this->field_0x55487c = 200;
        DAT_PathFindingState.updatePathLinkageLayerForEachBuildingAtEachTile();
        DAT_PathFindingState.updateSeparateAreaTileMap(1);
        this->forceUpdateMacroLayerFlag = TRUE;
        this->field_0x55487c = 500;
        DAT_MinimapViewState.setTileColorsDependingOnMapSize(0, 100);
        DAT_MinimapViewState.setMapPropertyDependingOnMapSize(0, 100);
        DAT_GameCore.isInGame = FALSE;
        OpenSHC::UI::MenuItems::General::ResetInGameInterfaceState();
    }

}
}
