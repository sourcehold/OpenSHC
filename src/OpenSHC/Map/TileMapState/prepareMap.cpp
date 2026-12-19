#pragma warning(disable : 4996)

#include "../TileMapState.func.hpp"

#include "OpenSHC/AI/AIVState.func.hpp"
#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/WildlifeState.func.hpp"
#include "OpenSHC/Rendering/ViewportRenderState.func.hpp"
#include "OpenSHC/Text/UserTextHandler.func.hpp"
#include "OpenSHC/UI/HoveredState.func.hpp"
#include "OpenSHC/UI/MenuItems/General.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/Game/GameMode.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_AIVState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_HoveredState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_UserTextHandlerState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"
#include "OpenSHC/Globals/DAT_WallAndPitchState.hpp"
#include "OpenSHC/Globals/DAT_WildlifeState.hpp"
#include "OpenSHC/Globals/FilePackagerObj.hpp"

namespace OpenSHC {
namespace Map {

    using OpenSHC::Game::GameMode;
    using OpenSHC::Game::GameMode2;

    // FUNCTION: STRONGHOLDCRUSADER 0x00512450
    void TileMapState::prepareMap()
    {
        int savedX = DAT_ViewportRenderState.viewportState.viewportX;
        int savedY = DAT_ViewportRenderState.viewportState.viewportY;
        if (DAT_GameSynchronyState.currentGameModeCopy_SEC_Section1106 == OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER) {
            DAT_GameSynchronyState.currentGameMode = OpenSHC::Game::GM_SKIRMISH_SINGLE_PLAYER;
            DAT_GameSynchronyState.isHost = TRUE;
            char* name = DAT_UserTextHandlerState.getTextArrayPointer(0);
            strcpy(DAT_GameSynchronyState.DAT_PlayerNames[1], name);
            DAT_AIVState.syncAIPlayerNamesAndBuildIntervals();
            DAT_GameSynchronyState.currentPlayerSlotID = 1;
        } else if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_CAMPAIGN_MISSION) {
            if (DAT_GameCore.missionNumber1to20 < 16) {
                DAT_GameSynchronyState.currentGameMode = OpenSHC::Game::GM_SOLITARY;
            }
        } else if (DAT_GameCore.gameMode_2 == OpenSHC::Game::GM_BUILDERUnk) {
            DAT_GameSynchronyState.currentGameMode = OpenSHC::Game::GM_SOLITARY;
        }

        this->changeMapOrientation((MapOrientation)this->mapOrientation);
        DAT_PathFindingState.searchGeneration = 1;
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(DAT_TileMapState.WalkLayer), 0, DAT_TileMapState.WalkLayer);
        DAT_ViewportRenderState.viewportState.viewportX = savedX;
        DAT_ViewportRenderState.viewportState.viewportY = savedY;
        DAT_ViewportRenderState.setViewportBasedOnMapSize();
        DAT_ViewportRenderState.setTileSystemMemoryLookupArrays();
        DAT_ViewportRenderState.tweakValidTilesToExcludeMapBorders();
        DAT_BuildingsState.maxBuildingsCount = 2000;
        DAT_UnitsState.maxUnitCount = 2500;
        DAT_PathFindingState.maxClimbDataCount = 200;
        DAT_EntityState.maxEntityCount = 3000;
        this->currentMoatCount = 16000;
        DAT_LandscapeState.maxTreeCount = 2000;
        this->maxPitchDitchCount = 4000;
        this->resetHeightAndMapBorders(this->mapSize);
        this->toggleFlatView(0);
        DAT_TileMapState.field_0x5548d0 = 0;
        DAT_TileMapState.flatViewToggleValue2 = 0;
        this->setChangedLayerToThreeAndMapping0x40x40();
        this->forceUpdateLogicalAndMiscDisplayLayers = 1;
        this->forceUpdateTextureTilemap = 1;
        this->forceUpdateGFXLayers = 1;
        this->forceUpdateMacroLayerFlag = 1;
        this->field_0x55487c = 500;

        DAT_TribesState.upgradeTribeArrayLayoutForMapVersion(
            (PackagedFileMagicNum)FilePackagerObj.versionNumOfCurrentFileTypeUnk,
            (PackagedFileMagicNum)FilePackagerObj.packagerMapVersionNumUnk);
        DAT_TroopValueState.uselessFunction((PackagedFileMagicNum)FilePackagerObj.versionNumOfCurrentFileTypeUnk,
            (PackagedFileMagicNum)FilePackagerObj.packagerMapVersionNumUnk);
        DAT_UnitsState.upgradeMapFormatForUnits((PackagedFileMagicNum)FilePackagerObj.versionNumOfCurrentFileTypeUnk,
            (PackagedFileMagicNum)FilePackagerObj.packagerMapVersionNumUnk);
        DAT_TileMapState.upgradeMapFormatLogicLayer(
            (PackagedFileMagicNum)FilePackagerObj.versionNumOfCurrentFileTypeUnk,
            (PackagedFileMagicNum)FilePackagerObj.packagerMapVersionNumUnk);
        DAT_BuildingsState.upgradeBuildingsForMapVersion(FilePackagerObj.versionNumOfCurrentFileTypeUnk,
            (PackagedFileMagicNum)FilePackagerObj.packagerMapVersionNumUnk);
        DAT_LandscapeState.upgradeTreesAndRocksForMapVersion(
            (PackagedFileMagicNum)FilePackagerObj.versionNumOfCurrentFileTypeUnk,
            (PackagedFileMagicNum)FilePackagerObj.packagerMapVersionNumUnk);
        DAT_TribesState.upgradeMapTribesState((PackagedFileMagicNum)FilePackagerObj.versionNumOfCurrentFileTypeUnk,
            (PackagedFileMagicNum)FilePackagerObj.packagerMapVersionNumUnk);
        DAT_GameState.migrateGameStateForMapVersion(
            (PackagedFileMagicNum)FilePackagerObj.versionNumOfCurrentFileTypeUnk,
            (PackagedFileMagicNum)FilePackagerObj.packagerMapVersionNumUnk);
        DAT_EntityState.handleMapVersionUpgrade((PackagedFileMagicNum)FilePackagerObj.versionNumOfCurrentFileTypeUnk,
            (PackagedFileMagicNum)FilePackagerObj.packagerMapVersionNumUnk);
        this->recountTotalOwnedMoats();
        DAT_PathFindingState.updatePathLinkageLayerForEachBuildingAtEachTile();
        DAT_PathFindingState.updateSeparateAreaTileMap(1);
        DAT_BuildingsState.updatePathLinkageLayerForAllBuildings();
        DAT_PathFindingState.updateClimbData();
        DAT_BuildingsState.clearBuildingValueWhenStateIsTwo();
        DAT_LandscapeState.setCurrentTimeOnSomeTrees();
        DAT_LandscapeState.resetWind();
        this->collectCliffEdgeTilesForClimbData();
        this->clearInvalidMoatEntries();
        DAT_GameState.initializeGameStateAfterMapLoad();
        DAT_MapPropertiesState.sortEventsByDate();
        DAT_BuildingsState.applyVersionUpgradeAccessibilityRecompute(
            (PackagedFileMagicNum)FilePackagerObj.versionNumOfCurrentFileTypeUnk,
            (PackagedFileMagicNum)FilePackagerObj.packagerMapVersionNumUnk);
        DAT_PathFindingState.updateSeparateAreaTileMap(1);
        DAT_BuildingsState.updatePathLinkageLayerForAllBuildings();

        for (int row = 0; row < countof(DAT_WildlifeState.grid); row++) {
            DAT_WildlifeState.updateWildlifeGrid(row);
        }
        DAT_WildlifeState.updateWildlife();
        DAT_WildlifeState.updateSection1034Info();
        DAT_WildlifeState.updateNofFpoints();
        OpenSHC::UI::MenuItems::General::ResetSomeValuesFunctionUnk();
        DAT_WallAndPitchState.countdown = 0;
        DAT_HoveredState.clearHoveredState();
        DAT_GameCore.gamePausedLogical = 0xffffffff;
        DAT_GameState.processGameTick();
        DAT_PathFindingState.updateSeparateAreaTileMap(1);
        DAT_MinimapViewState.setTileColorsDependingOnMapSize(0, 100);
        DAT_MinimapViewState.setMapPropertyDependingOnMapSize(0, 100);
    }

}
}
