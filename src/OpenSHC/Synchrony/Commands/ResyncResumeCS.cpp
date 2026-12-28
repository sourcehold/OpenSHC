#include "../Commands.func.hpp"

#include "OpenSHC/Game/GameStateStructures.func.hpp"
#include "OpenSHC/IO/LowLevelMemory.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Map/WildlifeState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_EntityState.hpp"
#include "OpenSHC/Globals/DAT_GameCore.hpp"
#include "OpenSHC/Globals/DAT_GameState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_LandscapeState.hpp"
#include "OpenSHC/Globals/DAT_LowLevelMemory.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_UnitsState.hpp"
#include "OpenSHC/Globals/DAT_WildlifeState.hpp"
#include "OpenSHC/Globals/SEC_RNG.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x0048FDC0
    // FUNCTION: STRONGHOLDCRUSADER 0x0048FCB0
    void Commands::ResyncResumeCS()
    {
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        DAT_GameSynchronyState.DAT_CommandSize = 64;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameCore.uniqueGameObjectTracker, 4,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&SEC_RNG.currentNumber2, 4,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&SEC_RNG.index2, 4,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_TileMapState.SEC_Section1052, 4,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_TileMapState.SEC_Section1053, 4,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_TileMapState.SEC_Section1054, 4,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_TileMapState.moatTileCount, 4,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_LandscapeState.wind,
                sizeof(DAT_LandscapeState.wind), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameCore.mapTimeInTicks, 4,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameState.gameTicksLoadBalancer, 4,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameCore.uniqueGameObjectTracker, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&SEC_RNG.currentNumber2, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&SEC_RNG.index2, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_TileMapState.SEC_Section1052, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_TileMapState.SEC_Section1053, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_TileMapState.SEC_Section1054, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_TileMapState.moatTileCount, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_LandscapeState.wind,
            sizeof(DAT_LandscapeState.wind), OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
            OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameCore.mapTimeInTicks, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameState.gameTicksLoadBalancer, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_TileMapState.collectCliffEdgeTilesForClimbData();
        DAT_TileMapState.generateDustClouds();
        DAT_GameSynchronyState.syncStatus = 3;
        DAT_PathFindingState.searchGeneration = 1;
        DAT_LowLevelMemory.fillMemory_ByteValue(sizeof(DAT_TileMapState.WalkLayer), 0, DAT_TileMapState.WalkLayer);
        for (int row = 0; row < 40; ++row) {
            DAT_WildlifeState.updateWildlifeGrid(row);
        }
        DAT_MinimapViewState.triggerMinimapRedraw(1);
        DAT_EntityState.maxEntityCount = OPENSHC_MAX_ENTITIES;
        DAT_BuildingsState.maxBuildingsCount = 2000;
        DAT_LandscapeState.maxTreeCount = 2000;
        DAT_UnitsState.maxUnitCount = OPENSHC_MAX_UNITS;
        DAT_TileMapState.currentMoatCount = 16000;
        DAT_TileMapState.maxPitchDitchCount = 4000;
        DAT_GameState.processPeasantsForBuildings();
        DAT_PathFindingState.toggleUpdateSeparateAreaTileMap = 1;
        DAT_TileMapState.mapLayoutChanged = 1;
        DAT_WildlifeState.updateWildlife();
        DAT_WildlifeState.updateSection1034Info();
        DAT_WildlifeState.updateNofFpoints();
        if (DAT_GameSynchronyState.isHost) {
            DAT_GameSynchronyState.announcementReceiveTime = timeGetTime();
            DAT_GameSynchronyState.announcementReceivedBool = FALSE;
        }
        DAT_GameSynchronyState.timeSkirmishGameStart = timeGetTime();
        DAT_GameSynchronyState.recomputeHashesAndSendResync(1);
        DAT_GameSynchronyState.DAT_HashCountdown = 1;
        for (int player = 0; player < countof(DAT_GameSynchronyState.DAT_PlayerMatchTimes); ++player) {
            DAT_GameSynchronyState.DAT_PlayerMatchTimes[player] = player;
        }
    }

}
}
