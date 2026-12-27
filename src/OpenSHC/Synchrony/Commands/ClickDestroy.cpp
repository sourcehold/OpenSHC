#include "../Commands.func.hpp"

#include "OpenSHC/Map/Buildings/BuildingsState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/Synchrony/CommandsConstants.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_BuildingsState.hpp"
#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x00482890
    // FUNCTION: STRONGHOLDCRUSADER 0x004826C0
    void Commands::ClickDestroy()
    {
        DAT_GameSynchronyState.DAT_CommandSize = 5;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0,
                4, OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam1,
                1, OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0, 4,
            OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        char readBuffer;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&readBuffer, 1,
            OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.DAT_GameCommandParam1 = readBuffer;
        if (DAT_GameSynchronyState.DAT_GameCommandParam1 == -1) {
            uint const moatID = DAT_TileMapState.returnOwnedMoatAtTile(DAT_GameSynchronyState.DAT_GameCommandParam0);
            int const tile = DAT_GameSynchronyState.DAT_GameCommandParam0;
            if (moatID != 0) {
                DAT_TileMapState.moats[moatID].fillProgress = 0;
                DAT_TileMapState.removeMoat(moatID, tile);
            }
            DAT_TileMapState.MiscDisplayLayer[DAT_GameSynchronyState.DAT_GameCommandParam0] &= ~1024;
            return;
        }
        if (DAT_TileMapState.HeightLayer[DAT_GameSynchronyState.DAT_GameCommandParam0]
                - DAT_TileMapState.DefaultHeightLayer[DAT_GameSynchronyState.DAT_GameCommandParam0]
            <= OpenSHC::Synchrony::Commands::EWRF_LOW_WALL_MAX_HEIGHT) {
            DAT_GameSynchronyState.DAT_GameCommandParam1 = (int)DAT_GameSynchronyState.DAT_GameCommandParam1
                / OpenSHC::Synchrony::Commands::EWRF_LOW_WALL_REFUND_DIVISOR;
        }
        DAT_BuildingsState.giveBackResourceForDestroyedBuilding(
            -1, DAT_GameSynchronyState.protocolInvokerPlayerID, DAT_GameSynchronyState.DAT_GameCommandParam1);
        DAT_TileMapState.spawnEraserTileEffect(
            DAT_GameSynchronyState.protocolInvokerPlayerID, DAT_GameSynchronyState.DAT_GameCommandParam0);
    }

}
}
