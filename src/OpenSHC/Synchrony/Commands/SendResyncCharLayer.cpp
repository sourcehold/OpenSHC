#include "../Commands.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00483C30
    // FUNCTION: STRONGHOLDCRUSADER 0x00483A00
    void Commands::SendResyncCharLayer()
    {
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        // the layer's number, the chunk's number and one chunk of the layer: 2512 tiles of one byte each
        DAT_GameSynchronyState.DAT_CommandSize = 2520;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.DAT_CommandActionPlan = OpenSHC::Synchrony::GCS_EXECUTE;
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0,
                4, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam1,
                4, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            switch (DAT_GameSynchronyState.DAT_GameCommandParam0) {
            case 10:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState.DamageLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512], 2512,
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                break;
            case 11:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState.LuminesenceLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512], 2512,
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                break;
            case 12:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState.WallOwnerLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512], 2512,
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                break;
            case 13:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState.PathLinkageLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512], 2512,
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                break;
            case 14:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState.OccupancyLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512], 2512,
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                break;
            case 15:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState.HeightLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512], 2512,
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                break;
            case 16:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState.AIInfoLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512], 2512,
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                break;
            case 17:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState.AIZoneLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512], 2512,
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                break;
            case 18:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState.SEC_TileMap1104[DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512], 2512,
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                break;
            case 19:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState.unitDeathHeatMap[DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512], 2512,
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                break;
            case 20:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState
                        .SEC_PathfindingCostTileMap1105[0][DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512],
                    2512, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                break;
            case 21:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState
                        .SEC_PathfindingCostTileMap1105[1][DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512],
                    2512, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                break;
            case 22:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState
                        .SEC_PathfindingCostTileMap1105[2][DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512],
                    2512, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                break;
            case 23:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState
                        .SEC_PathfindingCostTileMap1105[3][DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512],
                    2512, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                break;
            case 24:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState
                        .SEC_PathfindingCostTileMap1105[4][DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512],
                    2512, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                break;
            case 25:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState
                        .SEC_PathfindingCostTileMap1105[5][DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512],
                    2512, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                break;
            case 26:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState
                        .SEC_PathfindingCostTileMap1105[6][DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512],
                    2512, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                break;
            case 27:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState
                        .SEC_PathfindingCostTileMap1105[7][DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512],
                    2512, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                break;
            case 28:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState
                        .SEC_PathfindingCostTileMap1105[8][DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512],
                    2512, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                break;
            }
            return;
        }
        // only the clients take the host's copy of the layer
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE
            || DAT_GameSynchronyState.isHost) {
            return;
        }
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam1, 4,
            OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        switch (DAT_GameSynchronyState.DAT_GameCommandParam0) {
        case 10:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState.DamageLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512], 2512,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        case 11:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState.LuminesenceLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512], 2512,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        case 12:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState.WallOwnerLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512], 2512,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        case 13:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState.PathLinkageLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512], 2512,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        case 14:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState.OccupancyLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512], 2512,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        case 15:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState.HeightLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512], 2512,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        case 16:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState.AIInfoLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512], 2512,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        case 17:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState.AIZoneLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512], 2512,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        case 18:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState.SEC_TileMap1104[DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512], 2512,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        case 19:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState.unitDeathHeatMap[DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512], 2512,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        case 20:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState
                    .SEC_PathfindingCostTileMap1105[0][DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512],
                2512, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        case 21:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState
                    .SEC_PathfindingCostTileMap1105[1][DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512],
                2512, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        case 22:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState
                    .SEC_PathfindingCostTileMap1105[2][DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512],
                2512, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        case 23:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState
                    .SEC_PathfindingCostTileMap1105[3][DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512],
                2512, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        case 24:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState
                    .SEC_PathfindingCostTileMap1105[4][DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512],
                2512, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        case 25:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState
                    .SEC_PathfindingCostTileMap1105[5][DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512],
                2512, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        case 26:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState
                    .SEC_PathfindingCostTileMap1105[6][DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512],
                2512, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        case 27:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState
                    .SEC_PathfindingCostTileMap1105[7][DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512],
                2512, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        case 28:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState
                    .SEC_PathfindingCostTileMap1105[8][DAT_GameSynchronyState.DAT_GameCommandParam1 * 2512],
                2512, OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        }
    }

}
}
