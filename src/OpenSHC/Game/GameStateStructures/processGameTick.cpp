#include "../GameStateStructures.func.hpp"

#include "OpenSHC/AI/AIVState.func.hpp"
#include "OpenSHC/Game/GameCore.func.hpp"
#include "OpenSHC/Global.func.hpp"
#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/Entities/EntityState.func.hpp"
#include "OpenSHC/Map/LandscapeState.func.hpp"
#include "OpenSHC/Map/MapPropertiesState.func.hpp"
#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/Units/TribesState.func.hpp"
#include "OpenSHC/Map/Units/TroopValueState.func.hpp"
#include "OpenSHC/Map/Units/UnitsState.func.hpp"
#include "OpenSHC/Map/WallAndPitchState.func.hpp"
#include "OpenSHC/Random/RNG.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/HoveredState.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/Game/GameMode2.hpp"
#include "OpenSHC/Synchrony/GameCommandType.hpp"
#include "OpenSHC/WindowsHelper/Enums/BOOLEnum.hpp"

#include "OpenSHC/Globals/DAT_AIVState.hpp"
#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_HoveredState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_MapPropertiesState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_RotateMapOrPullDownTerrain.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_TribesState.hpp"
#include "OpenSHC/Globals/DAT_TroopValueState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_WallAndPitchState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Game {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0045CF20
    // FUNCTION: STRONGHOLDCRUSADER 0x0045CD10
    void GameStateStructures::processGameTick()
    {
        DAT_RotateMapOrPullDownTerrain = 0;
        if (DAT_GameSynchronyState.isSaveInProgress != 0) {
            if (DAT_GameSynchronyState.isHost) {
                DAT_GameSynchronyState.checkGameLagStatusAndKickAccordingly();
                return;
            }
            return;
        }
        if (DAT_GameSynchronyState.syncStatus != 0) {
            if (DAT_GameSynchronyState.isHost) {
                if (DAT_GameSynchronyState.syncStatus == 10) {
                    DAT_GameSynchronyState.checkLagAndSyncStatus();
                    return;
                }
                if (DAT_GameSynchronyState.syncStatus == 1) {
                    DAT_GameSynchronyState.broadcastDesyncResyncCommands();
                    return;
                }
                if (DAT_GameSynchronyState.syncStatus == 2) {
                    DAT_GameSynchronyState.sendPendingResyncCommandsInBudget();
                    return;
                }
                if (DAT_GameSynchronyState.syncStatus > 2) {
                    DAT_GameSynchronyState.advanceSyncStatusAndKickLaggers();
                    return;
                }
            } else {
                if (DAT_GameSynchronyState.syncStatus == 10) {
                    DAT_GameSynchronyState.syncStatus = 11;
                    DAT_GameSynchronyState.queueCommand(Synchrony::GCT_SHARE_GAME_STATE_PARTIAL_HASHES);
                    return;
                }
                if (DAT_GameSynchronyState.syncStatus == 1) {
                    DAT_GameSynchronyState.syncStatus = 2;
                    DAT_GameSynchronyState.queueCommand(Synchrony::GCT_SHARE_DESYNC_HASHES);
                    return;
                }
                if (DAT_GameSynchronyState.syncStatus == 3) {
                    DAT_GameSynchronyState.syncStatus = 4;
                    DAT_GameSynchronyState.queueCommand(Synchrony::GCT_REPORT_RESYNC_FINISHED);
                    return;
                }
            }
            return;
        }
        if (DAT_GameSynchronyState.quitGameVoteState != 0
            && timeGetTime() - DAT_GameSynchronyState.quitGameVoteRequestTime > 11000) {
            DAT_GameSynchronyState.DAT_GameCommandParam0 = 2;
            DAT_GameSynchronyState.queueCommand(Synchrony::GCT_SEND_QUIT_GAME_VOTE);
        }
        if (DAT_GameCore.getAreWeInAInGameMenu()
            && (DAT_GameCore.gamePausedLogical == 0 || (int)DAT_TileMapState.DAT_FutureMapOrientation < 8)
            && !DAT_GameCore.isGameHaltingMenuOpen()) {
            SEC_RNG.nextRandomNumber2();
            SEC_RNG.nextRandomNumber1();
            ++DAT_GameCore.mapTimeInTicks;
            DAT_GameState.processSingleTimeTick();
        }
        if ((int)DAT_TileMapState.DAT_FutureMapOrientation < 8) {
            DAT_RotateMapOrPullDownTerrain = 1;
        }
        DAT_TileMapState.processMapOrientationChange();
        DAT_TileMapState.updateShowHiLayerOrResetChangedLayer();
        DAT_TileMapState.rotateFearFactorBuildingVariations();
        DAT_BuildingsState.updatePathLinkageForGatesKeepsSiegeTowers();
        DAT_PathFindingState.updateSeparateAreaTileMap(0);
        DAT_TileMapState.updateLogicAndMiscDisplayLayers();
        DAT_TileMapState.updateMacroLayer();
        // called when rotating the screen
        DAT_TileMapState.updateGfxLayer();
        // also called when rotating the screen
        DAT_TileMapState.updateGFXLayers();
        DAT_PathFindingState.setChangedLayerZeroBasedOn40x40Layer(0);
        DAT_BuildingsState.subtractPitchAndMoatFromStartingGoldInSiegeThatMode();
        DAT_MinimapViewState.clearOldSpawnMoment();
        // Game ignores pause if certain right-click actions are made
        if (DAT_RotateMapOrPullDownTerrain == 0) {
            if ((int)DAT_GameCore.gamePausedLogical > 0) {
                return;
            }
            if (DAT_GameCore.gamePausedLogical == 0) {
                if (DAT_GameCore.isGameHaltingMenuOpen()) {
                    return;
                }
            } else {
                DAT_GameCore.gamePausedLogical = 0;
            }
        }
        if (DAT_GameCore.gameMode_2 == GM_EDITOR && DAT_GameCore.isTimeHalted2 != 0) {
            return;
        }
        if (!DAT_GameCore.getAreWeInAInGameMenu()) {
            return;
        }
        // From here on only gets called if game is unpaused
        this->resetCountsAndStatistics();
        this->resetBuildingsCurrentIndexCounter();
        DAT_LandscapeState.updateWind();
        DAT_PathFindingState.isAreaPairCacheValid = 0;
        DAT_PathFindingState.updateClimbData();
        DAT_BuildingsState.updateBuildings();
        DAT_TileMapState.updatePitchDitches();
        DAT_LandscapeState.updateTrees();
        DAT_MapPropertiesState.processSingleplayerEvents();
        DAT_GameSynchronyState.checkSkirmishGameDefeat();
        DAT_AIVState.updateBuildingsStateAndUpdateAIBuildingDecisions();
        DAT_TroopValueState.aiControlNonSkirmishUnitMovement();
        DAT_UnitsState.updateUnits();
        DAT_EntityState.updateEntities();
        DAT_UnitsState.removeUnitsSameTileLinkageIfNoLongerApplicable();
        this->processFoodConsumption();
        this->computePopulationStatistics();
        DAT_TribesState.updateTribeUnitAssignments();
        DAT_TribesState.updateTribes();
        DAT_TribesState.spawnQueuedReinforcementWaves();
        DAT_TribesState.respawnDeer();
        DAT_TileMapState.generateDustClouds();
        DAT_TileMapState.updateSignpostNoBuildDistanceGrowth();
        // the original calls this empty function as a TileMapState member (this in ecx); the generated header has it as
        // a global, so pass the object through a one-argument __fastcall pointer
        ((void(__fastcall*)(Map::TileMapState*))Global::DoNothing)(&DAT_TileMapState);
        DAT_WallAndPitchState.updateDestructionConfirmationCountdown();
        DAT_HoveredState.clearInvalidatedHoverStates();
        this->computeArmySizeLimit();
    }

}
}
