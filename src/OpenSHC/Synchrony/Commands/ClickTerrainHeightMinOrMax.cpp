#include "../Commands.func.hpp"

#include "OpenSHC/Map/Navigation/PathFindingState.func.hpp"
#include "OpenSHC/Map/TileMapState.func.hpp"
#include "OpenSHC/Synchrony/GameSynchronyState.func.hpp"
#include "OpenSHC/UI/MinimapViewState.func.hpp"
#include "OpenSHC/Map/MapConstants.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterLocation.hpp"
#include "OpenSHC/Synchrony/GameCommandParameterReadWrite.hpp"
#include "OpenSHC/Synchrony/GameCommandScheduling.hpp"

#include "OpenSHC/Globals/DAT_GameSynchronyState.hpp"
#include "OpenSHC/Globals/DAT_MinimapViewState.hpp"
#include "OpenSHC/Globals/DAT_PathFindingState.hpp"
#include "OpenSHC/Globals/DAT_TileMapState.hpp"
#include "OpenSHC/Globals/DAT_ViewportRenderState.hpp"

namespace OpenSHC {
namespace Synchrony {

    // FUNCTION: STRONGHOLDCRUSADEREXTREME 0x004818C0
    // FUNCTION: STRONGHOLDCRUSADER 0x004816F0
    void Commands::ClickTerrainHeightMinOrMax()
    {
        DAT_GameSynchronyState.DAT_CommandSize = 6;
        if (DAT_GameSynchronyState.DAT_CommandActionPlan == OpenSHC::Synchrony::GCS_SCHEDULE_AND_SEND) {
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0,
                2, OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam1,
                2, OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam2,
                1, OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam3,
                1, OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS,
                OpenSHC::Synchrony::GCPRW_SERIALIZE_INTO_PARAM_1);
            return;
        }
        if (DAT_GameSynchronyState.DAT_CommandActionPlan != OpenSHC::Synchrony::GCS_EXECUTE) {
            return;
        }
        DAT_GameSynchronyState.DAT_GameCommandParam0 = 0;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam0, 2,
            OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.DAT_GameCommandParam1 = 0;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam1, 2,
            OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.DAT_GameCommandParam2 = 0;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&DAT_GameSynchronyState.DAT_GameCommandParam2, 1,
            OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        char readBuffer;
        DAT_GameSynchronyState.serializeOrDeserializeCommandParameter(&readBuffer, 1,
            OpenSHC::Synchrony::GCPL_DYNAMIC_COMMAND_DATA_ADDRESS, OpenSHC::Synchrony::GCPRW_DESERIALIZE_FROM_PARAM1);
        DAT_GameSynchronyState.DAT_GameCommandParam3 = readBuffer;
        if (((DAT_GameSynchronyState.DAT_GameCommandParam0 >= 0
                 && DAT_GameSynchronyState.DAT_GameCommandParam0 <= Map::MC_MAP_XY_LIMIT_INCLUSIVE)
                && (DAT_GameSynchronyState.DAT_GameCommandParam1 <= Map::MC_MAP_XY_LIMIT_INCLUSIVE))
            && (DAT_ViewportRenderState.validTiles[DAT_GameSynchronyState.DAT_GameCommandParam1 * Map::MC_MAP_XY_LIMIT
                    + DAT_GameSynchronyState.DAT_GameCommandParam0]
                != 0)) {
            DAT_TileMapState.useTerrainHeightBrush(
                DAT_ViewportRenderState.translationMatrix[DAT_GameSynchronyState.DAT_GameCommandParam1].addXgetTile
                    + DAT_GameSynchronyState.DAT_GameCommandParam0,
                DAT_GameSynchronyState.DAT_GameCommandParam1, DAT_GameSynchronyState.DAT_GameCommandParam2,
                DAT_GameSynchronyState.DAT_GameCommandParam3);
            DAT_PathFindingState.updateWalkAndPathLayer(
                9, DAT_GameSynchronyState.DAT_GameCommandParam0, DAT_GameSynchronyState.DAT_GameCommandParam1);
            DAT_TileMapState.forceUpdateMacroLayerFlag = TRUE;
            DAT_MinimapViewState.triggerMinimapRedraw(2);
        }
    }

}
}
