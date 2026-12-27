#include "../Commands.func.hpp"

#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004842F0
    // FUNCTION: STRONGHOLDCRUSADER 0x004840C0
    void Commands::ResyncShortLayer()
    {
        DAT_GameSynchronyState.DAT_GameCommandArray[DAT_GameSynchronyState.DAT_CurrentGameCommandID].time = 0;
        // the layer's number, the chunk's number and one chunk of the layer: 1256 tiles, 2512 bytes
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
            case 1:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState.RandomLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 1256], 2512,
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                break;
            case 2:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState.WalkLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 1256], 2512,
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                break;
            case 3:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState.OrganismLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 1256], 2512,
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                break;
            case 4:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState.BuildingLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 1256], 2512,
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                break;
            case 5:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState.UnitLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 1256], 2512,
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                break;
            case 6:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState.EntityLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 1256], 2512,
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                break;
            case 7:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState.CertainPathLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 1256], 2512,
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                break;
            case 8:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState.PathConnectionLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 1256], 2512,
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
                    OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
                break;
            case 9:
                DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                    &DAT_TileMapState.MacroLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 1256], 2512,
                    OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS,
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
        case 1:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState.RandomLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 1256], 2512,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        case 2:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState.WalkLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 1256], 2512,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        case 3:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState.OrganismLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 1256], 2512,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        case 4:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState.BuildingLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 1256], 2512,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        case 5:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState.UnitLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 1256], 2512,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        case 6:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState.EntityLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 1256], 2512,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        case 7:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState.CertainPathLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 1256], 2512,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        case 8:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState.PathConnectionLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 1256], 2512,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        case 9:
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(
                &DAT_TileMapState.MacroLayer[DAT_GameSynchronyState.DAT_GameCommandParam1 * 1256], 2512,
                OpenSHC::Synchrony::GCPL_FIXED_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
            break;
        }
    }

}
}
